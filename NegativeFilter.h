#ifndef IMAGE__PROCESSOR_NEGATIVEFILTER_H
#define IMAGE__PROCESSOR_NEGATIVEFILTER_H

#include "FilterFactory.h"

Filter* CreateNegativeFilterFromCmdArgs(const FilterDescription* fd);

class NegativeFilter : public Filter {
public:
    NegativeFilter() = default;

    bool Apply(Bmp& img) const final;
};

#endif  // IMAGE__PROCESSOR_NEGATIVEFILTER_H
