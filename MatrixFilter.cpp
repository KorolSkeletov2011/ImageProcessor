//
// Created by ivang on 22.10.2025.
//

#include "MatrixFilter.h"

MatrixFilter::MatrixFilter(const std::vector<float> &matrix) {
    const int d = 9;
    if (matrix.size() != d) {
        throw std::logic_error("Incorrect matrix size for Matrix Filter");
    }
    matrix_ = matrix;
}

void MatrixFilter::ApplyMatrix(Bmp &img) const {
    size_t w = img.GetWidth();
    size_t h = img.GetHeight();
    std::vector<Bmp::Rgb> newdata(w * h);
    const int tr = 3;
    for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) {
            float r = 0;
            float g = 0;
            float b = 0;
            for (int dx = -1; dx <= 1; ++dx) {
                for (int dy = -1; dy <= 1; ++dy) {
                    r += img.GetPixel(std::max(0, x + dx), std::max(0, y + dy)).r * matrix_[(dx + 1) + (dy + 1) * tr];
                    g += img.GetPixel(std::max(0, x + dx), std::max(0, y + dy)).g * matrix_[(dx + 1) + (dy + 1) * tr];
                    b += img.GetPixel(std::max(0, x + dx), std::max(0, y + dy)).b * matrix_[(dx + 1) + (dy + 1) * tr];
                }
                newdata[y * w + x] = Bmp::Rgb(r, g, b);
            }
        }
    }
    for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) {
            img.GetPixel(x, y) = newdata[y * w + x];
        }
    }
}

bool MatrixFilter::Apply(Bmp &img) const {
    ApplyMatrix(img);
    return true;
}
