#pragma once

#include "imgart/image.h"
#include <functional>
#include <string>

namespace imgart {

// A filter is just a function that takes an image and returns a new one.
// No inheritance hierarchy needed — keeps things simple and composable.
using Filter = std::function<Image(const Image&)>;

// Filter factory functions — each returns a configured Filter
Filter make_grayscale();
Filter make_blur(int radius);
Filter make_edge_detect();       // Sobel operator
Filter make_quantize(int colors); // Median-cut color quantization

} // namespace imgart