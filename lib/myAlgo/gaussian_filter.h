#pragma once

#include "image.h"

namespace myalgo {

GrayImage gaussian_filter(const GrayImage& image, double sigma, int radius = -1);

}  // namespace myalgo
