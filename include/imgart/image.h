#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <stdexcept>

namespace imgart {

struct Pixel {
    uint8_t r, g, b, a;
};

class Image {
public:
    // Construct empty image with given dimensions
    Image(int width, int height);

    // Load from file
    static Image load(const std::string& path);

    // Save to file (format inferred from extension)
    void save(const std::string& path) const;

    // Dimensions
    int width() const { return width_; }
    int height() const { return height_; }
    int channels() const { return 4; } // always RGBA internally

    // Pixel access — bounds-checked in debug, raw in release
    Pixel& at(int x, int y);
    const Pixel& at(int x, int y) const;

    // Raw buffer access for performance-critical filter loops
    uint8_t* data() { return data_.get(); }
    const uint8_t* data() const { return data_.get(); }
    size_t size_bytes() const { return static_cast<size_t>(width_) * height_ * 4; }

    // Copy and move semantics
    Image(const Image& other);
    Image& operator=(const Image& other);
    Image(Image&& other) noexcept;
    Image& operator=(Image&& other) noexcept;

    ~Image() = default; // unique_ptr handles cleanup

private:
    int width_;
    int height_;
    std::unique_ptr<uint8_t[]> data_;
};

} // namespace imgart