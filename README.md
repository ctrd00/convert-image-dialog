# Convert Image

A Qt/KDE dialog for batch-converting images between formats, similar to the
macOS "Convert Image" quick action. Conversion is handled by ImageMagick's
Magick++ library.

## Features

- Convert to **JPEG** or **PNG**
- Resize to preset dimensions (Actual Size, Large, Medium, Small)
- Optionally strip EXIF / XMP / IPTC metadata
- Accepts one or more input files as command-line arguments

## Project structure

```
convert-dialog/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── ConvertDialog.h / .cpp   — dialog UI
│   └── ImageConverter.h / .cpp  — conversion logic (shared with tests)
└── tests/
    ├── CMakeLists.txt
    ├── ConversionTest.cpp
    └── images/
        ├── Lena.jpeg
        └── Lena.png
```

---

## Dependencies

| Dependency | Purpose |
|---|---|
| CMake ≥ 3.20 | Build system |
| Qt 6 (Core, Widgets) | UI framework |
| ImageMagick / Magick++ | Image conversion |
| pkg-config | Magick++ discovery |
| ECM ≥ 5.90 | KDE CMake modules (Linux / KDE only) |
| KF6 CoreAddons, I18n, WidgetsAddons | KDE integration (Linux / KDE only) |

---

## Building on macOS

### 1. Install dependencies

```sh
brew install cmake pkg-config qt imagemagick extra-cmake-modules
```

### 2. Configure

```sh
cmake -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DUSE_KDE=OFF \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt);$(brew --prefix)"
```

`USE_KDE` defaults to `OFF` on macOS, so the flag is optional but shown here
for clarity. Without KDE the app uses plain Qt widgets and `QMessageBox` for
error reporting.

### 3. Build

```sh
cmake --build build -j2
```

The binary is at `build/convert-dialog`.

---

## Building on Linux / KDE

### 1. Install dependencies (Debian / Ubuntu example)

```sh
sudo apt install cmake pkg-config \
  qt6-base-dev \
  extra-cmake-modules \
  libkf6coreaddons-dev libkf6i18n-dev libkf6widgetsaddons-dev \
  libmagick++-dev
```

### 2. Configure

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
```

`USE_KDE` defaults to `ON` on Linux. To build without KDE:

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release -DUSE_KDE=OFF
```

### 3. Build

```sh
cmake --build build -j$(nproc)
```

---

## Running

Pass image files as arguments:

```sh
./build/convert-dialog /path/to/photo.heic /path/to/another.jpg
```

The dialog opens once; on clicking **Convert**, all files are processed and
written to the same directory as each input with the new extension.

---

## Testing

Tests use Qt Test and CTest. They are built automatically alongside the main
target.

### Run all tests

```sh
ctest --test-dir build --output-on-failure
```

### Run with verbose output

```sh
ctest --test-dir build -V
```

### Test coverage

| Test | Input | Expected output format |
|---|---|---|
| `testJpegToPng` | `tests/images/Lena.jpeg` | PNG |
| `testPngToJpeg` | `tests/images/Lena.png` | JPEG |

Each test copies the fixture into a temporary directory, calls `convertImage`
from `ImageConverter`, then verifies that the output file exists, carries the
correct extension, and is identified as the right format by Magick++.
