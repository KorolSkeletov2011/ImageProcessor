#ifndef IMAGE__PROCESSOR_CROPFILTER_H
#define IMAGE__PROCESSOR_CROPFILTER_H

#include "FilterFactory.h"
#include <cctype>

Filter* CreateCropFilterFromCmdArgs(const FilterDescription* fd);

int Convert(const std::string& size);

class CropFilter : public Filter {
public:
    CropFilter(size_t width, size_t height);

    bool Apply(Bmp& img) const final;

private:
    size_t width_, height_;
};

#endif  // IMAGE__PROCESSOR_CROPFILTER_H
