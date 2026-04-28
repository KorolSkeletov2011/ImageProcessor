#ifndef IMAGE__PROCESSOR_FILTER_H
#define IMAGE__PROCESSOR_FILTER_H

#include "Bmp.h"

class Filter {
public:
    virtual ~Filter() = default;

    virtual bool Apply(Bmp& img) const = 0;
};

#endif  // IMAGE__PROCESSOR_FILTER_H
