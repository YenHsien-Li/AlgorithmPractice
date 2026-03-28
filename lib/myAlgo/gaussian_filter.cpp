#include "gaussian_filter.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace myalgo {
namespace {

int resolve_radius(double sigma, int radius) {
    if (sigma <= 0.0) {
        throw std::invalid_argument("sigma must be greater than zero");
    }

    if (radius >= 0) {
        return radius;
    }

    return std::max(1, static_cast<int>(std::ceil(sigma * 3.0)));
}

std::vector<double> make_kernel(double sigma, int radius) {
    std::vector<double> kernel(static_cast<std::size_t>(radius * 2 + 1), 0.0);
    double sum = 0.0;

    for (int offset = -radius; offset <= radius; ++offset) {
        const double exponent = -(offset * offset) / (2.0 * sigma * sigma);
        const double value = std::exp(exponent);
        kernel[static_cast<std::size_t>(offset + radius)] = value;
        sum += value;
    }

    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}

std::size_t clamp_index(int value, std::size_t upper_bound) {
    if (value < 0) {
        return 0;
    }

    const auto max_index = static_cast<int>(upper_bound - 1);
    if (value > max_index) {
        return static_cast<std::size_t>(max_index);
    }

    return static_cast<std::size_t>(value);
}

GrayImage convolve_horizontal(const GrayImage& image, const std::vector<double>& kernel, int radius) {
    GrayImage output(image.width, image.height);

    for (std::size_t y = 0; y < image.height; ++y) {
        for (std::size_t x = 0; x < image.width; ++x) {
            double accum = 0.0;
            for (int offset = -radius; offset <= radius; ++offset) {
                const auto sample_x = clamp_index(static_cast<int>(x) + offset, image.width);
                accum += image.at(sample_x, y) * kernel[static_cast<std::size_t>(offset + radius)];
            }
            output.at(x, y) = accum;
        }
    }

    return output;
}

GrayImage convolve_vertical(const GrayImage& image, const std::vector<double>& kernel, int radius) {
    GrayImage output(image.width, image.height);

    for (std::size_t y = 0; y < image.height; ++y) {
        for (std::size_t x = 0; x < image.width; ++x) {
            double accum = 0.0;
            for (int offset = -radius; offset <= radius; ++offset) {
                const auto sample_y = clamp_index(static_cast<int>(y) + offset, image.height);
                accum += image.at(x, sample_y) * kernel[static_cast<std::size_t>(offset + radius)];
            }
            output.at(x, y) = accum;
        }
    }

    return output;
}

}  // namespace

GrayImage gaussian_filter(const GrayImage& image, double sigma, int radius) {
    if (image.width == 0 || image.height == 0) {
        throw std::invalid_argument("image dimensions must be greater than zero");
    }

    const int kernel_radius = resolve_radius(sigma, radius);
    const auto kernel = make_kernel(sigma, kernel_radius);

    const auto horizontal = convolve_horizontal(image, kernel, kernel_radius);
    return convolve_vertical(horizontal, kernel, kernel_radius);
}

}  // namespace myalgo
