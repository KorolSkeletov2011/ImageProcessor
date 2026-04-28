#include "Bmp.h"

Bmp::Rgb::Rgb(float r, float g, float b) : r(r), g(g), b(b) {
    Normalize();
}

Bmp::Rgb::Rgb(const Bmp::Rgb &other) {
    r = other.r;
    g = other.g;
    b = other.b;
    Normalize();
}

Bmp::Rgb Bmp::Rgb::operator+(const Bmp::Rgb &a) const {
    return Rgb(r + a.r, g + a.g, b + a.b);
}

void Bmp::Rgb::Normalize() {
    r = std::max(0.f, std::min(r, 1.f));
    g = std::max(0.f, std::min(g, 1.f));
    b = std::max(0.f, std::min(b, 1.f));
}

Bmp::Rgb Bmp::Rgb::operator*(float x) const {
    return Rgb(x * r, x * g, x * b);
}

size_t Bmp::GetWidth() const {
    return width_;
}

size_t Bmp::GetHeight() const {
    return height_;
}

Bmp::Rgb &Bmp::GetPixel(size_t x, size_t y) {
    x = std::min(x, width_ - 1);
    y = std::min(y, height_ - 1);
    return data_[y * width_ + x];
}

const Bmp::Rgb &Bmp::GetPixel(size_t x, size_t y) const {
    x = std::min(x, width_ - 1);
    y = std::min(y, height_ - 1);
    return data_[y * width_ + x];
}

void Bmp::SetPixel(size_t x, size_t y, const Bmp::Rgb &rgb) {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Coordinates out of range");
    }
    data_[y * width_ + x] = rgb;
}

void Bmp::Resize(size_t width, size_t height) {
    if (width == 0 || height == 0) {
        throw std::invalid_argument("Bad arguments for resize");
    }

    size_t nwidth = std::min(width, width_);
    size_t nheight = std::min(height, height_);
    std::vector<Rgb> newdata(nwidth * nheight);

    for (int x = 0; x < nwidth; ++x) {
        for (int y = 0; y < nheight; ++y) {
            newdata[y * nwidth + x] = GetPixel(x, y);
        }
    }
    width_ = nwidth;
    height_ = nheight;
    std::swap(data_, newdata);
}

void Bmp::ConvertRbg(std::ifstream &file, bool top) {
    uint32_t rs = width_ * 3;
    const int dpp = 255;
    uint32_t padding = (4 - (rs % 4)) % 4;
    for (uint32_t y = 0; y < height_; ++y) {
        uint32_t image_y = top ? y : height_ - 1 - y;
        for (uint32_t x = 0; x < width_; ++x) {
            uint8_t blue = 0;
            uint8_t green = 0;
            uint8_t red = 0;
            file.read(reinterpret_cast<char *>(&blue), 1);
            file.read(reinterpret_cast<char *>(&green), 1);
            file.read(reinterpret_cast<char *>(&red), 1);
            GetPixel(x, image_y).r = static_cast<float>(red) * 1.f / dpp;
            GetPixel(x, image_y).g = static_cast<float>(green) * 1.f / dpp;
            GetPixel(x, image_y).b = static_cast<float>(blue) * 1.f / dpp;
        }
        file.seekg(padding, std::ios::cur);
        if (!file) {
            return;
        }
    }
}

#include "iostream"

bool Bmp::CheckHeaders(const BmpInfoHeader &info_header, const BmpFileHeader &file_header) {
    const int16_t ox = 0x4D42;
    const uint32_t sr = 40;
    const uint16_t dv = 24;
    return file_header.file_type == ox && info_header.size == sr && info_header.planes == 1 && info_header.bits == dv &&
           info_header.compression == 0 && info_header.height != 0 && info_header.width > 0;
}

void Bmp::Load(const std::string &filename) {
    std::ifstream file(filename, std::ios_base::binary);
    if (!file) {
        //        throw std::invalid_argument("Empty file");
    }
    BmpFileHeader file_header;
    BmpInfoHeader info_header;
    file.read(reinterpret_cast<char *>(&file_header), sizeof(file_header));
    file.read(reinterpret_cast<char *>(&info_header), sizeof(info_header));

    if (!CheckHeaders(info_header, file_header)) {
        throw std::invalid_argument("Wrong file format");
    }

    file.seekg(file_header.offset_data, file.beg);
    width_ = std::abs(info_header.width);
    height_ = std::abs(info_header.height);
    uint32_t data_size = info_header.width * info_header.height;
    data_.resize(data_size);
    ConvertRbg(file, info_header.height < 0);
}

void Bmp::Save(const std::string &filename) const {
    std::ofstream file(filename, std::ios_base::binary);
    if (!file) {
        throw std::invalid_argument("Empty file");
    }
    uint32_t rs = width_ * 3;
    rs += (4 - (rs % 4)) % 4;
    uint32_t sz = sizeof(BmpInfoHeader) + sizeof(BmpFileHeader);
    const int16_t ox = 0x4D42;
    const uint32_t sr = 40;
    const uint16_t dv = 24;
    const int32_t dvv = 2835;
    BmpFileHeader file_header = {
        ox, static_cast<int32_t>(sz * rs * height_), 0, 0, static_cast<int32_t>(sz),
    };
    BmpInfoHeader info_header = {sr,
                                 static_cast<int32_t>(width_),
                                 static_cast<int32_t>(height_),
                                 1,
                                 dv,
                                 0,
                                 rs * static_cast<uint32_t>(height_),
                                 dvv,
                                 dvv,
                                 0,
                                 0};
    file.write(reinterpret_cast<const char *>(&file_header), sizeof(file_header));
    file.write(reinterpret_cast<const char *>(&info_header), sizeof(info_header));
    GetRgb(file);
}

void Bmp::GetRgb(std::ofstream &file) const {
    const int dv = 255;
    uint32_t rs = width_ * 3;
    uint32_t padding = (4 - (rs % 4)) % 4;
    for (uint32_t y = 0; y < height_; ++y) {
        const uint32_t image_y = height_ - 1 - y;
        for (uint32_t x = 0; x < width_; ++x) {
            const Rgb &rgb = GetPixel(x, image_y);
            uint8_t blue = static_cast<uint8_t>(rgb.b * dv);
            uint8_t green = static_cast<uint8_t>(rgb.g * dv);
            uint8_t red = static_cast<uint8_t>(rgb.r * dv);
            file.write(reinterpret_cast<const char *>(&blue), 1);
            file.write(reinterpret_cast<const char *>(&green), 1);
            file.write(reinterpret_cast<const char *>(&red), 1);
        }
        for (uint32_t i = 0; i < padding; ++i) {
            uint8_t padding_byte = 0;
            file.write(reinterpret_cast<const char *>(&padding_byte), 1);
        }
    }
}
