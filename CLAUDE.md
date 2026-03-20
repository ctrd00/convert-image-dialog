# CLAUDE.md — convert-dialog

## What this project is

A Qt/KDE image conversion dialog, modelled on the macOS "Convert Image" quick
action. It is a command-line-launched modal dialog: the user selects options
and clicks Convert; the app exits when the dialog is dismissed.

Input files are passed as positional arguments:
```sh
./build/convert-dialog image1.heic image2.png
```

---

## Project layout

```
convert-dialog/
├── CMakeLists.txt              — root build file
├── src/
│   ├── main.cpp                — entry point, KAboutData setup, launches dialog
│   ├── ConvertDialog.h/.cpp    — modal dialog UI (Qt widgets)
│   └── ImageConverter.h/.cpp  — conversion logic; used by dialog and tests
└── tests/
    ├── CMakeLists.txt
    ├── ConversionTest.cpp      — Qt Test suite (CTest)
    └── images/
        ├── Lena.jpeg
        └── Lena.png
```

**Key separation:** `ImageConverter` is a plain free function with no UI
dependency. `ConvertDialog` calls it and owns all Qt widget code. Tests import
`ImageConverter` directly, never touching the dialog.

---

## Build system

CMake 3.20+, C++17, `CMAKE_AUTOMOC ON`.

### CMake option

| Option | Default (macOS) | Default (Linux) | Effect |
|---|---|---|---|
| `USE_KDE` | `OFF` | `ON` | Links KF6 and activates `#ifdef WITH_KDE` code paths |

When `USE_KDE=OFF` the project has no KDE dependency — only Qt6 and Magick++.

### macOS build (no KDE)

```sh
brew install cmake pkg-config qt imagemagick extra-cmake-modules

cmake -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DUSE_KDE=OFF \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt);$(brew --prefix)"

cmake --build build -j2
```

### Linux/KDE build

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

After any structural change (moving files, editing CMakeLists) delete `build/`
and reconfigure from scratch.

---

## Key implementation details

### ImageConverter interface

```cpp
bool convertImage(const QString &inputPath,
                  const QString &format,   // "jpg" or "png"
                  int percent,             // 0 = actual size, 80/50/30 = scale
                  bool keepMeta,           // false = strip EXIF/XMP/IPTC
                  QString *outputPath = nullptr);
```

- Resize uses Magick++ percentage geometry (`"80%"`), which scales relative to
  the original — never upscales.
- Output is written to the same directory as the input. If the target extension
  matches the source, `_converted` is appended to the stem to avoid clobbering.
- JPEG output quality is fixed at 85.

### ConvertDialog UI structure

```
[Format:    ] [ JPEG ▼ ]
[Image Size:] [ Actual Size ▼ ]
[ ☑ Preserve Metadata ]
────────────────────────────
                [Cancel] [Convert to JPEG]
```

- Format combo drives the Convert button label ("Convert to JPEG" / "Convert to PNG").
- Size presets: Actual Size (0%), Large (80%), Medium (50%), Small (30%).
- Dialog is fixed-size (`QLayout::SetFixedSize`).
- All user-visible strings use `tr()` (compatible with both Qt-only and KDE builds).

### KDE vs Qt-only differences (`#ifdef WITH_KDE`)

| Feature | With KDE | Without KDE |
|---|---|---|
| App metadata | `KAboutData` | `QApplication::set*` calls |
| Error dialog | `KMessageBox::errorList` | `QMessageBox::critical` |
| String macros | `i18n()` available | `tr()` only |

---

## Tests

```sh
ctest --test-dir build --output-on-failure
```

`TEST_IMAGES_DIR` is injected by CMake as a compile definition pointing to
`tests/images/`. Each test copies a fixture into a `QTemporaryDir` before
converting, so originals are never modified. Format verification uses
`Magick::Image::ping()` (metadata-only read) to check the output magick string.

Current test cases: `testJpegToPng`, `testPngToJpeg`.

---

## Conventions

- C++17 throughout; prefer `auto`, range-for, and `std::as_const`.
- No raw `new` without an immediate parent or owner (Qt object tree manages lifetime).
- Static lookup tables (`kFormats`, `kSizes`) live at file scope in
  `ConvertDialog.cpp` as `constexpr` C arrays — extend them there when adding
  formats or size presets.
- Do not add KDE-only APIs without guarding them with `#ifdef WITH_KDE`.
