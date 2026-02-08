#include "imgart/filters.h"
#include <algorithm>
#include <cmath>

namespace imgart {

Filter make_blur(int radius) {
    // Separable box blur: two 1D passes instead of one 2D pass
    // O(n * 2r) instead of O(n * r^2) — big deal for large radii
    return [radius](const Image& input) -> Image {
        int w = input.width();
        int h = input.height();
        Image temp(w, h);   // intermediate buffer for horizontal pass
        Image output(w, h); // final result after vertical pass

        int diameter = 2 * radius + 1;

        // Horizontal pass
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                int sum_r = 0, sum_g = 0, sum_b = 0, sum_a = 0;
                int count = 0;

                for (int dx = -radius; dx <= radius; ++dx) {
                    int sx = std::clamp(x + dx, 0, w - 1);
                    const auto& p = input.at(sx, y);
                    sum_r += p.r;
                    sum_g += p.g;
                    sum_b += p.b;
                    sum_a += p.a;
                    ++count;
                }

                temp.at(x, y) = {
                    static_cast<uint8_t>(sum_r / count),
                    static_cast<uint8_t>(sum_g / count),
                    static_cast<uint8_t>(sum_b / count),
                    static_cast<uint8_t>(sum_a / count)
                };
            }
        }

        // Vertical pass
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                int sum_r = 0, sum_g = 0, sum_b = 0, sum_a = 0;
                int count = 0;

                for (int dy = -radius; dy <= radius; ++dy) {
                    int sy = std::clamp(y + dy, 0, h - 1);
                    const auto& p = temp.at(x, sy);
                    sum_r += p.r;
                    sum_g += p.g;
                    sum_b += p.b;
                    sum_a += p.a;
                    ++count;
                }

                output.at(x, y) = {
                    static_cast<uint8_t>(sum_r / count),
                    static_cast<uint8_t>(sum_g / count),
                    static_cast<uint8_t>(sum_b / count),
                    static_cast<uint8_t>(sum_a / count)
                };
            }
        }

        return output;
    };
}

} // namespace imgart