#ifndef IMAGE__PROCESSOR_BMP_H
#define IMAGE__PROCESSOR_BMP_H

#include <cstdint>
#include <string>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <algorithm>

#pragma pack(push, 1)

struct BmpFileHeader {
    int16_t file_type;
    int32_t file_size;
    int16_t reserved1;
    int16_t reserved2;
    int32_t offset_data;
};

struct BmpInfoHeader {
    uint32_t size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bits;
    uint32_t compression;
    uint32_t image_size;
    int32_t hor_res;
    int32_t ver_res;
    uint32_t colors_cnt;
    uint32_t important_colors;
};

#pragma pack(pop)

class Bmp {
public:
    struct Rgb {
        float r;
        float g;
        float b;

        explicit Rgb(float r = 0, float g = 0, float b = 0);
        Rgb(const Rgb& other);
        void Normalize();

        Rgb operator+(const Rgb& a) const;
        Rgb operator*(float x) const;
    };

    Bmp() = default;

    void Load(const std::string& filename);
    void Save(const std::string& filename) const;

    Rgb& GetPixel(size_t x, size_t y);
    const Rgb& GetPixel(size_t x, size_t y) const;
    void SetPixel(size_t x, size_t y, const Rgb& rgb);

    void ConvertRbg(std::ifstream& file, bool top);
    void GetRgb(std::ofstream& file) const;

    bool CheckHeaders(const BmpInfoHeader& info_header, const BmpFileHeader& file_header);

    void Resize(size_t width, size_t height);

    size_t GetWidth() const;
    size_t GetHeight() const;

private:
    size_t width_;
    size_t height_;
    std::vector<Rgb> data_;
};

#endif  // IMAGE__PROCESSOR_BMP_H
