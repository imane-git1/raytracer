#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "io/jpeg_saver.h"

#include <cmath>
#include <stdexcept>
#include <vector>

namespace
{
  constexpr int jpegQuality = 90;

  unsigned char toByte(double channel)
  {
    return static_cast<unsigned char>(std::lround(channel * 255.0));
  }

  std::vector<unsigned char> toRgbBytes(const Image &image)
  {
    std::vector<unsigned char> bytes;
    bytes.reserve(static_cast<std::size_t>(image.width()) * image.height() * 3);
    for (unsigned row = 0; row < image.height(); ++row)
    {
      for (unsigned column = 0; column < image.width(); ++column)
      {
        const Colour &colour = image.pixel(column, row);
        bytes.push_back(toByte(colour.r()));
        bytes.push_back(toByte(colour.g()));
        bytes.push_back(toByte(colour.b()));
      }
    }
    return bytes;
  }
}

void JpegSaver::save(const Image &image, const std::string &outputPath)
{
  const std::vector<unsigned char> bytes = toRgbBytes(image);
  const int written = stbi_write_jpg(outputPath.c_str(), static_cast<int>(image.width()),
                                     static_cast<int>(image.height()), 3, bytes.data(),
                                     jpegQuality);
  if (written == 0)
    throw std::runtime_error("cannot write the JPEG file: " + outputPath);
}