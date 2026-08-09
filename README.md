🖼️ Конвертер изображений (WebP) — современный формат с лёгкостью
Версия: 1.0.0 | Лицензия: MIT | Статус: ✅ Активная разработка

https://img.shields.io/github/repo-size/yourusername/webp-converter https://img.shields.io/github/last-commit/yourusername/webp-converter https://img.shields.io/github/languages/count/yourusername/webp-converter

🌐 Описание
Конвертер изображений (WebP) — это консольная утилита для преобразования изображений в современный формат WebP, обеспечивающий лучшее сжатие по сравнению с JPEG и PNG при сохранении высокого качества. Программа поддерживает:

✅ Конвертация PNG, JPEG, BMP, TIFF, GIF в WebP

✅ Настройка качества сжатия (0–100)

✅ Режим сжатия без потерь (--lossless)

✅ Изменение размера изображения (пропорциональное или точное)

✅ Пакетная обработка всех поддерживаемых файлов в папке

✅ Прогресс-бар и подробные логи

✅ Перезапись существующих файлов или создание новых

✅ Рекурсивный обход подпапок

✅ Поддержка анимации WebP (для GIF) — опционально

Проект содержит 8 полноценных реализаций на разных языках программирования. Все версии используют проверенные библиотеки для работы с WebP и предоставляют единый интерфейс командной строки.

✨ Возможности
Функция	Описание
Конвертация в WebP	Из PNG, JPEG, BMP, TIFF, GIF
Качество (1–100)	Настройка степени сжатия (по умолчанию 85)
Без потерь	Режим lossless для PNG-подобного качества
Изменение размера	Пропорциональное или точное изменение ширины/высоты
Пакетная обработка	Обработка всех поддерживаемых файлов в директории
Прогресс-бар	Отображение хода выполнения
Перезапись	Опция перезаписи существующих файлов
Рекурсивный обход	Обработка файлов во всех подпапках
Анимация	Поддержка анимированных WebP из GIF (в некоторых реализациях)
Кроссплатформенность	Работает на Linux, macOS, Windows
📦 Установка и запуск
Каждая реализация находится в отдельной папке. Для запуска требуется соответствующий компилятор/интерпретатор и библиотеки.

Язык	Файл	Зависимости	Команда запуска
Python	convert.py	Pillow	pip install Pillow && python3 convert.py image.png
Go	convert.go	github.com/chai2010/webp	go mod init && go get github.com/chai2010/webp && go run convert.go image.png
Rust	convert.rs	image (с webp)	cargo add image && cargo run -- image.png
C++	convert.cpp	libwebp, libpng, libjpeg	g++ -std=c++17 -o convert convert.cpp -lwebp -lpng -ljpeg && ./convert image.png
Java	Convert.java	com.github.sealedtx:webp-imageio (или TwelveMonkeys)	javac -cp webp-imageio.jar Convert.java && java -cp .:webp-imageio.jar Convert image.png
C#	convert.cs	SixLabors.ImageSharp (с WebP)	dotnet add package SixLabors.ImageSharp && dotnet add package SixLabors.ImageSharp.Web && dotnet run image.png
Ruby	convert.rb	mini_magick	gem install mini_magick && ruby convert.rb image.png
Node.js	convert.js	sharp	npm install sharp && node convert.js image.png
Примечание: Для всех реализаций доступны общие опции: --quality N (качество), --lossless (без потерь), --resize WxH (изменение размера), --output DIR (папка для сохранения), --overwrite (перезапись), --recursive (обработка подпапок).

📂 Структура репозитория
text
.
├── README.md
├── python/
│   └── convert.py
├── go/
│   └── convert.go
├── rust/
│   ├── Cargo.toml
│   └── src/
│       └── main.rs
├── cpp/
│   └── convert.cpp
├── java/
│   └── Convert.java
├── csharp/
│   └── convert.cs
├── ruby/
│   └── convert.rb
└── javascript/
    ├── package.json
    └── convert.js
🎮 Использование
bash
# Конвертация одного файла
convert image.png

# Конвертация с качеством 90%
convert image.png --quality 90

# Режим без потерь
convert image.png --lossless

# Конвертация и изменение размера до 800x600
convert image.png --resize 800x600

# Пакетная конвертация всех изображений в папке
convert *.jpg

# Рекурсивная конвертация всех изображений в папке и подпапках
convert --recursive .

# Сохранение в другую папку
convert image.png --output ./webp

# Перезапись существующих WebP
convert image.png --overwrite
🛠️ Особенности реализаций
Python – использует Pillow (с поддержкой WebP через libwebp).

Go – webp библиотека от chai2010 (обёртка для libwebp).

Rust – image crate с включенным feature webp.

C++ – прямая работа с libwebp, libpng, libjpeg (максимальная производительность).

Java – webp-imageio или TwelveMonkeys ImageIO для поддержки WebP.

C# – SixLabors.ImageSharp с поддержкой WebP через дополнительные пакеты.

Ruby – mini_magick (обёртка для ImageMagick с поддержкой WebP).

Node.js – sharp (высокопроизводительная библиотека на основе libvips).

🤝 Вклад
PR и issues приветствуются. Добавляйте поддержку других форматов, улучшайте производительность, расширяйте функциональность.

📄 Лицензия
MIT License.
