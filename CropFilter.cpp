#include "CropFilter.h"

CropFilter::CropFilter(size_t width, size_t height) {
    width_ = width;
    height_ = height;
}

Filter* CreateCropFilterFromCmdArgs(const FilterDescription* fd) {
    if (fd->params.size() != 2) {
        throw std::invalid_argument("Incorrect number of arguments for Crop Filter");
    }
    return new CropFilter(Convert(fd->params[0]), Convert(fd->params[1]));
}

int Convert(const std::string& size) {
    for (auto& c : size) {
        if (!isdigit(c)) {
            throw std::invalid_argument("Incorrect parameter for Crop Filter");
        }
    }
    return std::stoi(size);
}

bool CropFilter::Apply(Bmp& img) const {
    img.Resize(width_, height_);
    return true;
}
