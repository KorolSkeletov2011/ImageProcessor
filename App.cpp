#include "App.h"
#include "iostream"

void App::RunApp(int argc, char** argv) {
    try {
        Parser parse(argc, argv);
        FilterCreatorFactory factory;
        FilterPipeline pipeline = factory.CreatePipeline(parse.GetData());
        Bmp img;
        img.Load(parse.GetInput());
        pipeline.Apply(img);
        img.Save(parse.GetOutput());
    } catch (const std::string& s) {
        //        std::cout << s << "\n";
    }
}