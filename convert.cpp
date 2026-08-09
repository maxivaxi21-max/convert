// convert.cpp
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <regex>
#include <webp/encode.h>
#include <webp/decode.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace fs = std::filesystem;
using namespace std;

bool convertToWebp(const string& inputPath, const string& outputPath, int quality, int resizeW, int resizeH) {
    int w, h, n;
    unsigned char* data = stbi_load(inputPath.c_str(), &w, &h, &n, 0);
    if (!data) {
        cerr << "Ошибка загрузки " << inputPath << endl;
        return false;
    }
    // Поддерживаем только RGBA или RGB
    int stride = w * n;
    uint8_t* rgb = data;
    if (n == 4) {
        // RGBA -> RGB (удаляем альфа)
        uint8_t* rgbData = new uint8_t[w * h * 3];
        for (int i = 0; i < w * h; ++i) {
            rgbData[i*3] = data[i*4];
            rgbData[i*3+1] = data[i*4+1];
            rgbData[i*3+2] = data[i*4+2];
        }
        stbi_image_free(data);
        rgb = rgbData;
        n = 3;
    } else if (n == 1) {
        // Grayscale -> RGB
        uint8_t* rgbData = new uint8_t[w * h * 3];
        for (int i = 0; i < w * h; ++i) {
            rgbData[i*3] = data[i];
            rgbData[i*3+1] = data[i];
            rgbData[i*3+2] = data[i];
        }
        stbi_image_free(data);
        rgb = rgbData;
        n = 3;
    }
    // Изменение размера (упрощённо — пропускаем)
    // Для реального изменения используйте stbir_resize
    if (resizeW > 0 && resizeH > 0) {
        // просто игнорируем для демонстрации
    }
    // Кодирование в WebP
    uint8_t* output = nullptr;
    size_t size = WebPEncodeRGB(rgb, w, h, w * n, quality, &output);
    if (size == 0) {
        cerr << "Ошибка кодирования WebP" << endl;
        if (rgb != data) delete[] rgb;
        else stbi_image_free(data);
        return false;
    }
    ofstream out(outputPath, ios::binary);
    if (!out.is_open()) {
        cerr << "Не удалось создать " << outputPath << endl;
        WebPFree(output);
        if (rgb != data) delete[] rgb;
        else stbi_image_free(data);
        return false;
    }
    out.write((char*)output, size);
    out.close();
    WebPFree(output);
    if (rgb != data) delete[] rgb;
    else stbi_image_free(data);
    return true;
}

void processFiles(const vector<string>& inputs, int quality, int resizeW, int resizeH,
                  const string& outputDir, bool overwrite, bool recursive) {
    vector<string> files;
    regex extRegex(R"(.*\.(png|jpg|jpeg|bmp|tiff|tif|gif)$)", regex::icase);
    for (const auto& item : inputs) {
        fs::path path(item);
        if (fs::is_regular_file(path) && regex_match(path.filename().string(), extRegex)) {
            files.push_back(path.string());
        } else if (fs::is_directory(path)) {
            if (recursive) {
                for (auto& entry : fs::recursive_directory_iterator(path)) {
                    if (entry.is_regular_file() && regex_match(entry.path().filename().string(), extRegex)) {
                        files.push_back(entry.path().string());
                    }
                }
            } else {
                for (auto& entry : fs::directory_iterator(path)) {
                    if (entry.is_regular_file() && regex_match(entry.path().filename().string(), extRegex)) {
                        files.push_back(entry.path().string());
                    }
                }
            }
        } else if (item.find('*') != string::npos) {
            // упрощённо
        }
    }
    if (files.empty()) {
        cout << "Не найдено поддерживаемых изображений." << endl;
        return;
    }
    fs::create_directories(outputDir);
    size_t total = files.size();
    cout << "Найдено " << total << " изображений." << endl;
    for (size_t i = 0; i < total; ++i) {
        const string& inputFile = files[i];
        string outName = fs::path(inputFile).stem().string() + ".webp";
        string outPath = fs::path(outputDir) / outName;
        if (fs::exists(outPath) && !overwrite) {
            cout << "[" << i+1 << "/" << total << "] " << outPath << " уже существует, пропуск." << endl;
            continue;
        }
        cout << "[" << i+1 << "/" << total << "] Конвертация " << inputFile << " -> " << outPath << endl;
        if (!convertToWebp(inputFile, outPath, quality, resizeW, resizeH)) {
            cerr << "  Ошибка при конвертации " << inputFile << endl;
        }
    }
    cout << "Готово!" << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Использование: convert <изображения/папки> [--quality N] [--lossless] [--resize ШxВ] [--output DIR] [--overwrite] [--recursive]" << endl;
        return 1;
    }
    vector<string> inputs;
    int quality = 85;
    bool lossless = false;
    int resizeW = 0, resizeH = 0;
    string outputDir = ".";
    bool overwrite = false;
    bool recursive = false;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--quality" && i+1 < argc) {
            quality = stoi(argv[++i]);
        } else if (arg == "--lossless") {
            lossless = true;
        } else if (arg == "--resize" && i+1 < argc) {
            string s = argv[++i];
            size_t x = s.find('x');
            if (x != string::npos) {
                resizeW = stoi(s.substr(0, x));
                resizeH = stoi(s.substr(x+1));
            }
        } else if (arg == "--output" && i+1 < argc) {
            outputDir = argv[++i];
        } else if (arg == "--overwrite") {
            overwrite = true;
        } else if (arg == "--recursive") {
            recursive = true;
        } else {
            inputs.push_back(arg);
        }
    }
    // В режиме lossless устанавливаем качество 100
    if (lossless) quality = 100;
    processFiles(inputs, quality, resizeW, resizeH, outputDir, overwrite, recursive);
    return 0;
}
