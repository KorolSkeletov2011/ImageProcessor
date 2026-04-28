#ifndef IMAGE__PROCESSOR_GRAYSCALEFILTER_H
#define IMAGE__PROCESSOR_GRAYSCALEFILTER_H

#include "FilterFactory.h"

Filter* CreateGrayscaleFilterFromCmdArgs(const FilterDescription* fd);

class GrayscaleFilter : public Filter {
public:
    GrayscaleFilter() = default;

    bool Apply(Bmp& img) const final;
};

#endif  // IMAGE__PROCESSOR_GRAYSCALEFILTER_H
