#pragma once

#include "image/image_saver.h"

class JpegSaver : public ImageSaver
{
public:
  void save(const Image &image, const std::string &outputPath) override;
};