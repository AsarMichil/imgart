#include "imgart/filters.h"
#include <vector>
#include <algorithm>
#include <numeric>

namespace imgart {

namespace {

struct ColorBox {
    std::vector<Pixel*> pixels;

    // Find which channel (R, G, B) has the widest range
    int widest_channel() const {
        uint8_t min_r = 255, max_r = 0;
        uint8_t min_g = 255, max_g = 0;
        uint8_t min_b = 255, max_b = 0;

        for (const auto* p : pixels) {
            min_r = std::min(min_r, p->r); max_r = std::max(max_r, p->r);
            min_g = std::min(min_g, p->g); max_g = std::max(max_g, p->g);
            min_b = std::min(min_b, p->b); max_b = std::max(max_b, p->b);
        }

        int range_r = max_r - min_r;
        int range_g = max_g - min_g;
        int range_b = max_b - min_b;

        if (range_r >= range_g && range_r >= range_b) return 0;
        if (range_g >= range_r && range_g >= range_b) return 1;
        return 2;
    }

    Pixel average_color() const {
        if (pixels.empty()) return {0, 0, 0, 255};
        uint64_t sum_r = 0, sum_g = 0, sum_b = 0;
        for (const auto* p : pixels) {
            sum_r += p->r;
            sum_g += p->g;
            sum_b += p->b;
        }
        size_t n = pixels.size();
        return {
            static_cast<uint8_t>(sum_r / n),
            static_cast<uint8_t>(sum_g / n),
            static_cast<uint8_t>(sum_b / n),
            255
        };
    }
};

} // anonymous namespace

Filter make_quantize(int target_colors) {
    return [target_colors](const Image& input) -> Image {
        Image output = input; // deep copy — we'll modify pixels in place
        int w = output.width();
        int h = output.height();

        // Collect all pixel pointers into one initial box
        std::vector<ColorBox> boxes;
        boxes.reserve(target_colors);

        ColorBox initial;
        initial.pixels.reserve(w * h);
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                initial.pixels.push_back(&output.at(x, y));
            }
        }
        boxes.push_back(std::move(initial));

        // Repeatedly split the box with the most pixels along its widest channel
        while (static_cast<int>(boxes.size()) < target_colors) {
            // Find largest box
            auto it = std::max_element(boxes.begin(), boxes.end(),
                [](const ColorBox& a, const ColorBox& b) {
                    return a.pixels.size() < b.pixels.size();
                });

            if (it->pixels.size() <= 1) break; // can't split further

            int channel = it->widest_channel();
            auto& px = it->pixels;

            // Sort by the widest channel
            std::sort(px.begin(), px.end(), [channel](const Pixel* a, const Pixel* b) {
                if (channel == 0) return a->r < b->r;
                if (channel == 1) return a->g < b->g;
                return a->b < b->b;
            });

            // Split at median
            size_t mid = px.size() / 2;
            ColorBox right;
            right.pixels.assign(px.begin() + mid, px.end());
            px.resize(mid);

            boxes.push_back(std::move(right));
        }

        // Assign each pixel the average color of its box
        for (const auto& box : boxes) {
            Pixel avg = box.average_color();
            for (auto* p : box.pixels) {
                p->r = avg.r;
                p->g = avg.g;
                p->b = avg.b;
                // preserve original alpha
            }
        }

        return output;
    };
}

} // namespace imgart