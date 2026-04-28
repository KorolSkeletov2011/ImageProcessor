#include "EdgeDetectionFilter.h"

EdgeDetectionFilter::EdgeDetectionFilter(float threshold) {
    threshold_ = threshold;
}

Filter* CreateEdgeDetectionFilterFromCmdArgs(const FilterDescription* fd) {
    if (fd->params.size() != 1) {
        throw std::invalid_argument("Incorrect number of parameters for Negative Filter");
    }
    if (!FloatCheck(fd->params[0])) {
        throw std::invalid_argument("Incorrect parameter for Edge Detection Filter");
    }
    return new EdgeDetectionFilter(std::stof(fd->params[0]));
}

bool EdgeDetectionFilter::Apply(Bmp& img) const {
    GrayscaleFilter g;
    g.Apply(img);
    MatrixFilter m({0, -1, 0, -1, 4, -1, 0, -1, 0});
    m.ApplyMatrix(img);
    for (int x = 0; x < img.GetWidth(); ++x) {
        for (int y = 0; y < img.GetHeight(); ++y) {
            Bmp::Rgb& p = img.GetPixel(x, y);
            p.r = p.g = p.g = p.r <= threshold_ ? 0.f : 1.f;
        }
    }
    return true;
}

bool FloatCheck(const std::string& str) {
    std::regex float_regex(
        "^[+-]?"
        "("
        "([0-9]+\\.[0-9]*)"
        "|(\\.[0-9]+)"
        "|([0-9]+)"
        ")"
        "([eE][+-]?[0-9]+)?"
        "$");

    return std::regex_match(str, float_regex);
}
