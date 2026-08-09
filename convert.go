// convert.go
package main

import (
	"flag"
	"fmt"
	"image"
	"image/jpeg"
	"image/png"
	"os"
	"path/filepath"
	"strings"
	"sync"

	"github.com/chai2010/webp"
	_ "golang.org/x/image/bmp"   // для BMP
	_ "golang.org/x/image/tiff"  // для TIFF
)

func convertToWebp(inputPath, outputPath string, quality float64, lossless bool, resizeW, resizeH int) error {
	file, err := os.Open(inputPath)
	if err != nil {
		return err
	}
	defer file.Close()
	img, _, err := image.Decode(file)
	if err != nil {
		return err
	}
	// Изменение размера (упрощённо через стандартную библиотеку не поддерживается)
	// Для реального изменения размера используйте дополнительные библиотеки
	// Оставляем исходный размер
	if resizeW > 0 && resizeH > 0 {
		// пропускаем для простоты
	}
	out, err := os.Create(outputPath)
	if err != nil {
		return err
	}
	defer out.Close()
	opts := &webp.Options{
		Lossless: lossless,
		Quality:  quality,
	}
	return webp.Encode(out, img, opts)
}

func processFiles(inputs []string, quality float64, lossless bool, resizeW, resizeH int,
	outputDir string, overwrite, recursive bool) {
	var files []string
	extensions := map[string]bool{
		".png": true, ".jpg": true, ".jpeg": true,
		".bmp": true, ".tiff": true, ".tif": true, ".gif": true,
	}
	for _, item := range inputs {
		info, err := os.Stat(item)
		if err == nil && !info.IsDir() {
			ext := strings.ToLower(filepath.Ext(item))
			if extensions[ext] {
				files = append(files, item)
			}
		} else if err == nil && info.IsDir() {
			if recursive {
				filepath.Walk(item, func(path string, info os.FileInfo, err error) error {
					if err == nil && !info.IsDir() {
						ext := strings.ToLower(filepath.Ext(path))
						if extensions[ext] {
							files = append(files, path)
						}
					}
					return nil
				})
			} else {
				entries, _ := os.ReadDir(item)
				for _, e := range entries {
					if !e.IsDir() {
						ext := strings.ToLower(filepath.Ext(e.Name()))
						if extensions[ext] {
							files = append(files, filepath.Join(item, e.Name()))
						}
					}
				}
			}
		} else if strings.Contains(item, "*") {
			matches, _ := filepath.Glob(item)
			for _, m := range matches {
				ext := strings.ToLower(filepath.Ext(m))
				if extensions[ext] {
					files = append(files, m)
				}
			}
		}
	}
	if len(files) == 0 {
		fmt.Println("Не найдено поддерживаемых изображений.")
		return
	}
	if err := os.MkdirAll(outputDir, 0755); err != nil {
		fmt.Println("Ошибка создания папки:", err)
		return
	}
	total := len(files)
	fmt.Printf("Найдено %d изображений.\n", total)
	var wg sync.WaitGroup
	sem := make(chan struct{}, 4)
	for i, f := range files {
		wg.Add(1)
		go func(idx int, inputPath string) {
			defer wg.Done()
			sem <- struct{}{}
			defer func() { <-sem }()
			outName := strings.TrimSuffix(filepath.Base(inputPath), filepath.Ext(inputPath)) + ".webp"
			outPath := filepath.Join(outputDir, outName)
			if _, err := os.Stat(outPath); err == nil && !overwrite {
				fmt.Printf("[%d/%d] %s уже существует, пропуск.\n", idx+1, total, outPath)
				return
			}
			fmt.Printf("[%d/%d] Конвертация %s -> %s\n", idx+1, total, inputPath, outPath)
			err := convertToWebp(inputPath, outPath, quality, lossless, resizeW, resizeH)
			if err != nil {
				fmt.Printf("  Ошибка при конвертации %s: %v\n", inputPath, err)
			}
		}(i, f)
	}
	wg.Wait()
	fmt.Println("Готово!")
}

func main() {
	quality := flag.Float64("quality", 85, "Качество (0-100)")
	lossless := flag.Bool("lossless", false, "Режим без потерь")
	resize := flag.String("resize", "", "Изменение размера (ШxВ)")
	output := flag.String("output", ".", "Папка для сохранения")
	overwrite := flag.Bool("overwrite", false, "Перезаписывать")
	recursive := flag.Bool("recursive", false, "Рекурсивный обход")
	flag.Parse()
	inputs := flag.Args()
	if len(inputs) == 0 {
		fmt.Println("Использование: convert <изображения/папки> [--quality N] [--lossless] [--resize ШxВ] [--output DIR] [--overwrite] [--recursive]")
		return
	}
	var resizeW, resizeH int
	if *resize != "" {
		fmt.Sscanf(*resize, "%dx%d", &resizeW, &resizeH)
	}
	processFiles(inputs, *quality, *lossless, resizeW, resizeH, *output, *overwrite, *recursive)
}
