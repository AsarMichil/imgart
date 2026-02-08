#include "imgart/image.h"
#include <cstring>
#include <algorithm>

// stb implementations — only compiled once, here
// ignore compilation warnings from stb_image
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"

#pragma clang diagnostic pop

namespace imgart {

Image::Image(int width, int height)
    : width_(width)
    , height_(height)
    , data_(std::make_unique<uint8_t[]>(static_cast<size_t>(width) * height * 4))
{
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Image dimensions must be positive");
    }
    // Zero-initialize
    std::memset(data_.get(), 0, size_bytes());
}

Image Image::load(const std::string& path) {
    int w, h, channels;
    // Force 4 channels (RGBA) regardless of source format
    uint8_t* raw = stbi_load(path.c_str(), &w, &h, &channels, 4);
    if (!raw) {
        throw std::runtime_error("Failed to load image: " + path + " — " + stbi_failure_reason());
    }

    Image img(w, h);
    std::memcpy(img.data_.get(), raw, img.size_bytes());
    stbi_image_free(raw);
    return img;
}

void Image::save(const std::string& path) const {
    // Determine format from extension
    size_t dot_pos = path.find_last_of('.');
    if (dot_pos == std::string::npos) {
        throw std::runtime_error("Output path must have a file extension (.png, .jpg, or .bmp): " + path);
    }
    
    auto ext = path.substr(dot_pos);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    int ok = 0;
    if (ext == ".png") {
        ok = stbi_write_png(path.c_str(), width_, height_, 4, data_.get(), width_ * 4);
    } else if (ext == ".jpg" || ext == ".jpeg") {
        ok = stbi_write_jpg(path.c_str(), width_, height_, 4, data_.get(), 90);
    } else if (ext == ".bmp") {
        ok = stbi_write_bmp(path.c_str(), width_, height_, 4, data_.get());
    } else {
        throw std::runtime_error("Unsupported output format: " + ext);
    }

    if (!ok) {
        throw std::runtime_error("Failed to write image: " + path);
    }
}

Pixel& Image::at(int x, int y) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        throw std::out_of_range("Pixel access out of bounds");
    }
    return reinterpret_cast<Pixel*>(data_.get())[y * width_ + x];
}

const Pixel& Image::at(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        throw std::out_of_range("Pixel access out of bounds");
    }
    return reinterpret_cast<const Pixel*>(data_.get())[y * width_ + x];
}

// Deep copy
Image::Image(const Image& other)
    : width_(other.width_)
    , height_(other.height_)
    , data_(std::make_unique<uint8_t[]>(other.size_bytes()))
{
    std::memcpy(data_.get(), other.data_.get(), size_bytes());
}

Image& Image::operator=(const Image& other) {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        data_ = std::make_unique<uint8_t[]>(other.size_bytes());
        std::memcpy(data_.get(), other.data_.get(), size_bytes());
    }
    return *this;
}

// Move — steal the guts, leave the source empty
Image::Image(Image&& other) noexcept
    : width_(other.width_)
    , height_(other.height_)
    , data_(std::move(other.data_))
{
    other.width_ = 0;
    other.height_ = 0;
}

Image& Image::operator=(Image&& other) noexcept {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        data_ = std::move(other.data_);
        other.width_ = 0;
        other.height_ = 0;
    }
    return *this;
}

} // namespace imgart