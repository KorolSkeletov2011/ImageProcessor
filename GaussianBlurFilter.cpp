#include "GaussianBlurFilter.h"

Filter* CreateGaussianBlurFilterFromCmdArgs(const FilterDescription* fd) {
    if (fd->params.size() != 1) {
        throw std::invalid_argument("Incorrect number of parameters for Gaussian Blur Filter");
    }
    if (!FloatCheck(fd->params[0])) {
        throw std::invalid_argument("Incorrect parameter for Gaussian Blur Filter");
    }
    return new GaussianBlurFilter(std::stof(fd->params[0]));
}

GaussianBlurFilter::GaussianBlurFilter(float sigma) {
    sigma_ = sigma;
}

void GaussianBlurFilter::Preps(int& radius, std::vector<float>& kernel) const {
    const int s = 3;
    radius = std::ceil(s * sigma_);
    kernel.resize(2 * radius + 1);
    float sum = 0.0;
    for (int i = -radius; i <= radius; i++) {
        float res = std::exp(-static_cast<float>(i * i) / (2 * sigma_ * sigma_));
        kernel[i + radius] = res;
        sum += res;
    }

    for (float& val : kernel) {
        val /= sum;
    }
}

bool GaussianBlurFilter::Apply(Bmp& img) const {
    int radius = 0;
    std::vector<float> kernel;
    Preps(radius, kernel);
    size_t height = img.GetHeight();
    size_t width = img.GetWidth();
    std::vector<Bmp::Rgb> pix(height * width);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            for (int dx = -radius; dx <= radius; ++dx) {
                pix[y * width + x] = pix[y * width + x] + img.GetPixel(std::max(0, x + dx), y) * kernel[dx + radius];
            }
        }
    }
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            img.GetPixel(x, y) = pix[y * width + x];
        }
    }
    pix.assign(pix.size(), Bmp::Rgb(0.f, 0.f, 0.f));
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            for (int dy = -radius; dy <= radius; ++dy) {
                pix[y * width + x] = pix[y * width + x] + (img.GetPixel(x, std::max(0, y + dy)) * kernel[dy + radius]);
            }
        }
    }
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            img.GetPixel(x, y) = pix[y * width + x];
        }
    }
    return true;
}
