#include "GrayscaleFilter.h"

Filter* CreateGrayscaleFilterFromCmdArgs(const FilterDescription* fd) {
    if (!fd->params.empty()) {
        throw std::invalid_argument("Incorrect number of parameters for Grayscale Filter");
    }
    return new GrayscaleFilter;
}

bool GrayscaleFilter::Apply(Bmp& img) const {
    const float r = 0.299;
    const float g = 0.587;
    const float b = 0.114;
    for (int x = 0; x < img.GetWidth(); ++x) {
        for (int y = 0; y < img.GetHeight(); ++y) {
            Bmp::Rgb& pixel = img.GetPixel(x, y);
            float s = r * pixel.r + g * pixel.g + b * pixel.b;
            pixel.r = pixel.g = pixel.b = s;
        }
    }
    return true;
}