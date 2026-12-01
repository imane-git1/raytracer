#include <catch2/catch_test_macros.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "image/image.h"
#include "io/jpeg_saver.h"

#include <cstdlib>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
  using Pixels = std::unique_ptr<unsigned char, decltype(&stbi_image_free)>;

  // A JPEG loses a little information, so bytes are compared within this margin.
  constexpr int byteMargin = 5;

  void requireByteNear(int actual, int expected)
  {
    REQUIRE(std::abs(actual - expected) <= byteMargin);
  }

  Pixels saveAndReload(const Image &image)
  {
    const std::string path =
        (std::filesystem::temp_directory_path() / "raytracer_test.jpg").string();
    JpegSaver saver;
    saver.save(image, path);

    int width = 0;
    int height = 0;
    int channels = 0;
    Pixels pixels(stbi_load(path.c_str(), &width, &height, &channels, 3), &stbi_image_free);
    std::filesystem::remove(path);

    REQUIRE(pixels.get() != nullptr);
    REQUIRE(width == static_cast<int>(image.width()));
    REQUIRE(height == static_cast<int>(image.height()));
    return pixels;
  }
}

TEST_CASE("a JPEG saver writes a file that can be read back", "[jpeg]")
{
  Image image(8, 8);
  for (unsigned row = 0; row < 8; ++row)
    for (unsigned column = 0; column < 8; ++column)
      image.setPixel(column, row, Colour(1, 0.5, 0));

  Pixels pixels = saveAndReload(image);

  requireByteNear(pixels.get()[0], 255);
  requireByteNear(pixels.get()[1], 128);
  requireByteNear(pixels.get()[2], 0);
}

TEST_CASE("a JPEG saver keeps the rows in order", "[jpeg]")
{
  Image image(16, 16);
  for (unsigned row = 0; row < 8; ++row)
    for (unsigned column = 0; column < 16; ++column)
      image.setPixel(column, row, Colour(1, 1, 1));

  Pixels pixels = saveAndReload(image);

  requireByteNear(pixels.get()[(2 * 16 + 4) * 3], 255);
  requireByteNear(pixels.get()[(13 * 16 + 4) * 3], 0);
}

TEST_CASE("a JPEG saver throws when the file cannot be written", "[jpeg]")
{
  JpegSaver saver;

  REQUIRE_THROWS_AS(saver.save(Image(2, 2), "/nonexistent-directory/image.jpg"),
                    std::runtime_error);
}