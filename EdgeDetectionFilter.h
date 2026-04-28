#ifndef IMAGE__PROCESSOR_EDGEDETECTIONFILTER_H
#define IMAGE__PROCESSOR_EDGEDETECTIONFILTER_H

#include "FilterFactory.h"
#include "MatrixFilter.h"
#include "GrayscaleFilter.h"
#include <regex>

Filter* CreateEdgeDetectionFilterFromCmdArgs(const FilterDescription* fd);

bool FloatCheck(const std::string& str);

class EdgeDetectionFilter : public Filter {
public:
    explicit EdgeDetectionFilter(float threshold);

    bool Apply(Bmp& img) const override;

private:
    float threshold_;
};

#endif  // IMAGE__PROCESSOR_EDGEDETECTIONFILTER_H
