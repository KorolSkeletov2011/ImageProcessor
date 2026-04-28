#ifndef IMAGE__PROCESSOR_SHARPENINGFILTER_H
#define IMAGE__PROCESSOR_SHARPENINGFILTER_H

#include "FilterFactory.h"
#include "MatrixFilter.h"

Filter* CreateSharpeningFilterFromCmdArgs(const FilterDescription* fd);

class SharpeningFilter : public Filter {
public:
    SharpeningFilter() = default;

    bool Apply(Bmp& img) const override;
};

#endif  // IMAGE__PROCESSOR_SHARPENINGFILTER_H