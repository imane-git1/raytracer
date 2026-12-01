# 10. Save JPEG files with stb_image_write

## Status

Accepted

## Context

The screening room's preview tool only opens JPEG files, so the renderer must write a JPEG. We keep the criteria of ADR 0005, and add one: the licence must be compatible with the MIT licence of our project. The other criteria are nothing to install, easy CMake integration, a readable interface, and little code of our own.

Options considered:

- **LodePNG.** Already in the project, but it writes PNG only.
- **libjpeg-turbo.** A dedicated JPEG library under the IJG and BSD licences. It is built with CMake, and its SIMD optimisations need NASM or Yasm.
- **stb_image_write.** A single header that writes JPEG with `stbi_write_jpg`, quality from 1 to 100, under the MIT or public domain licence.

## Decision

We use stb_image_write, pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799`, fetched with CMake `FetchContent`. Only `src/io/jpeg_saver.cpp` includes it and defines `STB_IMAGE_WRITE_IMPLEMENTATION`. `JpegSaver` implements the existing `ImageSaver` interface, so `main.cpp` and the renderer do not depend on the library.

## Consequences

- Nothing to install, and no extra build tool.
- JPEG compresses with loss, so tests compare pixels with a tolerance, not exactly.
- JPEG has no alpha channel: we write three bytes per pixel.
- `stbi_write_jpg` returns 0 on failure, so `JpegSaver` throws `std::runtime_error`, as `PngSaver` does.
- Reading the file back in a test needs a decoder (see the open point below).
- stb_image_write is offered under the MIT licence or in the public domain, so we use it under the same MIT licence as the project. We keep its licence notice with the code.