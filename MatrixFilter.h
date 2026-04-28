#ifndef IMAGE__PROCESSOR_MATRIXFILTER_H
#define IMAGE__PROCESSOR_MATRIXFILTER_H

#include "FilterFactory.h"

class MatrixFilter : public Filter {
public:
    MatrixFilter() = default;
    explicit MatrixFilter(const std::vector<float>& matrix);

    void ApplyMatrix(Bmp& img) const;

    bool Apply(Bmp& img) const override;

    std::vector<float> matrix_;
};

#endif  // IMAGE__PROCESSOR_MATRIXFILTER_H
