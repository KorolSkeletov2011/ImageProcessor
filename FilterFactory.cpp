#include "FilterFactory.h"

Filter* FilterCreatorFactory::CreateFilter(const FilterDescription* fd) {
    auto filter_creator_it = name_map_.find(fd->name);
    if (filter_creator_it == name_map_.end()) {
        return nullptr;
    }
    PFunFilterCreator filter_creator = filter_creator_it->second;
    if (!filter_creator) {
        throw std::logic_error("Creator cannot be null function.");
    }
    Filter* filter = filter_creator(fd);
    return filter;
}

FilterPipeline FilterCreatorFactory::CreatePipeline(const std::vector<FilterDescription*>& descriptions) {
    FilterPipeline pipeline;
    for (const FilterDescription* descr : descriptions) {
        Filter* filter = CreateFilter(descr);
        pipeline.AddFilter(filter);
    }
    return pipeline;
}

void FilterCreatorFactory::Registration() {
    RegisterFilterCreator("-crop", &CreateCropFilterFromCmdArgs);
    RegisterFilterCreator("-gs", &CreateGrayscaleFilterFromCmdArgs);
    RegisterFilterCreator("-neg", &CreateNegativeFilterFromCmdArgs);
    RegisterFilterCreator("-sharp", &CreateSharpeningFilterFromCmdArgs);
    RegisterFilterCreator("-edge", &CreateEdgeDetectionFilterFromCmdArgs);
    RegisterFilterCreator("-blur", &CreateGaussianBlurFilterFromCmdArgs);
}

void FilterCreatorFactory::RegisterFilterCreator(const std::string& filter_name, PFunFilterCreator filter_creator) {
    auto it = name_map_.find(filter_name);
    if (it != name_map_.end()) {
        throw std::logic_error("Redefinition of filter");
    }
    name_map_.insert({filter_name, filter_creator});
}

FilterCreatorFactory::FilterCreatorFactory() {
    Registration();
}
