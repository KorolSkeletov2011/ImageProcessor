#ifndef IMAGE__PROCESSOR_PARSER_H
#define IMAGE__PROCESSOR_PARSER_H

#include <algorithm>
#include <string>
#include <vector>
#include <stdexcept>

struct FilterDescription {
    std::string name;
    std::vector<std::string> params;
};

class Parser {
public:
    Parser(int argc, char** argv);
    ~Parser();

    std::string GetName() const;
    std::string GetInput() const;
    std::string GetOutput() const;
    std::vector<FilterDescription*>& GetData();

private:
    std::string name_;
    std::string input_;
    std::string output_;
    std::vector<FilterDescription*> filters_;

    void UnpackFilters(int argc, char** s);
};

#endif  // IMAGE__PROCESSOR_PARSER_H
