#include "FilterPipeline.h"

FilterPipeline::~FilterPipeline() {
    for (Filter* filter : coll_) {
        delete filter;
    }
}

bool FilterPipeline::Apply(Bmp& img) const {
    for (const Filter* filter : coll_) {
        if (!filter) {
            throw std::invalid_argument("Empty filter");
        }
        filter->Apply(img);
    }
    return true;
}

Filter* FilterPipeline::AddFilter(Filter* filter) {
    coll_.push_back(filter);
    return filter;
}
