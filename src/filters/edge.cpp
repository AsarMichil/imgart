#include "imgart/filters.h"
#include <cmath>
#include <algorithm>

namespace imgart {

Filter make_edge_detect() {
    return [](const Image& input) -> Image {
        Image output(input.width(), input.height());
        int w = input.width();
        int h = input.height();

        // Sobel kernels
        // Gx:              Gy:
        // -1  0  +1        -1 -2 -1
        // -2  0  +2         0  0  0
        // +1  0  +1        +1 +2 +1

        for (int y = 1; y < h - 1; ++y) {
            for (int x = 1; x < w - 1; ++x) {
                // Helper: get luminance at offset
                auto lum = [&](int dx, int dy) -> double {
                    const auto& p = input.at(x + dx, y + dy);
                    return 0.299 * p.r + 0.587 * p.g + 0.114 * p.b;
                };

                double gx = -1.0 * lum(-1, -1) + 1.0 * lum(1, -1)
                           + -2.0 * lum(-1,  0) + 2.0 * lum(1,  0)
                           + -1.0 * lum(-1,  1) + 1.0 * lum(1,  1);

                double gy = -1.0 * lum(-1, -1) - 2.0 * lum(0, -1) - 1.0 * lum(1, -1)
                           +  1.0 * lum(-1,  1) + 2.0 * lum(0,  1) + 1.0 * lum(1,  1);

                double magnitude = std::sqrt(gx * gx + gy * gy);
                uint8_t val = static_cast<uint8_t>(std::clamp(magnitude, 0.0, 255.0));

                output.at(x, y) = {val, val, val, 255};
            }
        }

        return output;
    };
}

} // namespace imgart