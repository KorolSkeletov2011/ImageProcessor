#ifndef IMAGE__PROCESSOR_FILTERPIPELINE_H
#define IMAGE__PROCESSOR_FILTERPIPELINE_H

#include <vector>
#include <stdexcept>

#include "Bmp.h"
#include "Filter.h"

class FilterPipeline {
public:
    using FilterCollection = std::vector<Filter*>;

    FilterPipeline() = default;
    ~FilterPipeline();

    bool Apply(Bmp& img) const;

    Filter* AddFilter(Filter* filter);

    size_t GetFilterCount() const {
        return coll_.size();
    }

protected:
    FilterCollection coll_;
};

#endif  // IMAGE__PROCESSOR_FILTERPIPELINE_H
