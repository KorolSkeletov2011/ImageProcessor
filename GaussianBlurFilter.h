#ifndef IMAGE__PROCESSOR_GAUSSIANBLURFILTER_H
#define IMAGE__PROCESSOR_GAUSSIANBLURFILTER_H

#include "FilterFactory.h"
#include "EdgeDetectionFilter.h"
#include <cmath>

Filter* CreateGaussianBlurFilterFromCmdArgs(const FilterDescription* fd);

class GaussianBlurFilter : public Filter {
public:
    explicit GaussianBlurFilter(float sigma);

    bool Apply(Bmp& img) const final;

    void Preps(int& radius, std::vector<float>& kernel) const;

private:
    float sigma_;
};

#endif  // IMAGE__PROCESSOR_GAUSSIANBLURFILTER_H
