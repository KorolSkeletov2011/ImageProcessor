#include "NegativeFilter.h"

Filter* CreateNegativeFilterFromCmdArgs(const FilterDescription* fd) {
    if (!fd->params.empty()) {
        throw std::invalid_argument("Incorrect number of parameters for Negative Filter");
    }
    return new NegativeFilter;
}

bool NegativeFilter::Apply(Bmp& img) const {
    for (int x = 0; x < img.GetWidth(); ++x) {
        for (int y = 0; y < img.GetHeight(); ++y) {
            Bmp::Rgb& pixel = img.GetPixel(x, y);
            pixel.r = 1 - pixel.r;
            pixel.g = 1 - pixel.g;
            pixel.b = 1 - pixel.b;
        }
    }
    return true;
}
