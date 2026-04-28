#ifndef IMAGE__PROCESSOR_FILTERFACTORY_H
#define IMAGE__PROCESSOR_FILTERFACTORY_H

#include <stdexcept>
#include <map>

#include "Parser.h"
#include "Filter.h"
#include "FilterPipeline.h"
#include "CropFilter.h"
#include "GrayscaleFilter.h"
#include "NegativeFilter.h"
#include "MatrixFilter.h"
#include "SharpeningFilter.h"
#include "EdgeDetectionFilter.h"
#include "GaussianBlurFilter.h"

class FilterCreatorFactory {
public:
    FilterCreatorFactory();

    using PFunFilterCreator = Filter* (*)(const FilterDescription* fd);

    Filter* CreateFilter(const FilterDescription* fd);

    FilterPipeline CreatePipeline(const std::vector<FilterDescription*>& descriptions);

    void Registration();

    void RegisterFilterCreator(const std::string& filter_name, PFunFilterCreator filter_creator);

protected:
    std::map<std::string, PFunFilterCreator> name_map_;
};

#endif  // IMAGE__PROCESSOR_FILTERFACTORY_H
