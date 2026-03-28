#include "gtest/gtest.h"

#include <stdexcept>

#include "myAlgo.h"

namespace {

using myalgo::GrayImage;
using myalgo::gaussian_filter;

TEST(GaussianFilterTest, PreservesConstantImage) {
    GrayImage image(3, 3, {
        5.0, 5.0, 5.0,
        5.0, 5.0, 5.0,
        5.0, 5.0, 5.0,
    });

    const auto filtered = gaussian_filter(image, 1.0, 1);

    ASSERT_EQ(filtered.width, image.width);
    ASSERT_EQ(filtered.height, image.height);
    for (double value : filtered.pixels) {
        EXPECT_NEAR(value, 5.0, 1e-9);
    }
}

TEST(GaussianFilterTest, BlursImpulseSymmetrically) {
    GrayImage image(3, 3);
    image.at(1, 1) = 1.0;

    const auto filtered = gaussian_filter(image, 1.0, 1);

    const double center = filtered.at(1, 1);
    const double left = filtered.at(0, 1);
    const double right = filtered.at(2, 1);
    const double top = filtered.at(1, 0);
    const double bottom = filtered.at(1, 2);
    const double corner = filtered.at(0, 0);

    EXPECT_GT(center, left);
    EXPECT_GT(left, corner);
    EXPECT_NEAR(left, right, 1e-9);
    EXPECT_NEAR(top, bottom, 1e-9);
    EXPECT_NEAR(left, top, 1e-9);

    double sum = 0.0;
    for (double value : filtered.pixels) {
        sum += value;
    }
    EXPECT_NEAR(sum, 1.0, 1e-9);
}

TEST(GaussianFilterTest, RejectsNonPositiveSigma) {
    GrayImage image(2, 2, {
        1.0, 2.0,
        3.0, 4.0,
    });

    EXPECT_THROW(gaussian_filter(image, 0.0), std::invalid_argument);
    EXPECT_THROW(gaussian_filter(image, -1.0), std::invalid_argument);
}

TEST(GaussianFilterTest, RejectsEmptyImage) {
    GrayImage image;

    EXPECT_THROW(gaussian_filter(image, 1.0), std::invalid_argument);
}

}  // namespace
