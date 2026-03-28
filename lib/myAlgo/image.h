#pragma once

#include <cstddef>
#include <vector>

namespace myalgo {

struct GrayImage {
    std::size_t width = 0;
    std::size_t height = 0;
    std::vector<double> pixels;

    GrayImage() = default;
    GrayImage(std::size_t image_width, std::size_t image_height);
    GrayImage(std::size_t image_width, std::size_t image_height, std::vector<double> image_pixels);

    double& at(std::size_t x, std::size_t y);
    double at(std::size_t x, std::size_t y) const;
};

}  // namespace myalgo
