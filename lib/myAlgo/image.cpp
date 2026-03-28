#include "image.h"

#include <stdexcept>

namespace myalgo {

GrayImage::GrayImage(std::size_t image_width, std::size_t image_height)
    : width(image_width),
      height(image_height),
      pixels(image_width * image_height, 0.0) {}

GrayImage::GrayImage(
    std::size_t image_width,
    std::size_t image_height,
    std::vector<double> image_pixels)
    : width(image_width),
      height(image_height),
      pixels(std::move(image_pixels)) {
    if (pixels.size() != width * height) {
        throw std::invalid_argument("image pixel count does not match dimensions");
    }
}

double& GrayImage::at(std::size_t x, std::size_t y) {
    return pixels.at(y * width + x);
}

double GrayImage::at(std::size_t x, std::size_t y) const {
    return pixels.at(y * width + x);
}

}  // namespace myalgo
