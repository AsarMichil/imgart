#include "imgart/filters.h"

namespace imgart {

Filter make_grayscale() {
    return [](const Image& input) -> Image {
        Image output(input.width(), input.height());

        for (int y = 0; y < input.height(); ++y) {
            for (int x = 0; x < input.width(); ++x) {
                const auto& p = input.at(x, y);
                // Luminance weights — matches human perception
                uint8_t gray = static_cast<uint8_t>(
                    0.299 * p.r + 0.587 * p.g + 0.114 * p.b
                );
                output.at(x, y) = {gray, gray, gray, p.a};
            }
        }

        return output;
    };
}

} // namespace imgart