#include "SharpeningFilter.h"

Filter *CreateSharpeningFilterFromCmdArgs(const FilterDescription *fd) {
    if (!fd->params.empty()) {
        throw std::invalid_argument("Incorrect number of parameters for Sharpening Filter");
    }
    return new SharpeningFilter();
}

bool SharpeningFilter::Apply(Bmp &img) const {
    const int p = 5;
    MatrixFilter m({0, -1, 0, -1, p, -1, 0, -1, 0});
    m.ApplyMatrix(img);
    return true;
}
