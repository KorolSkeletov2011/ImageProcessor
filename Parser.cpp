#include "Parser.h"

Parser::Parser(int argc, char** argv) {
    if (argc < 3) {
        throw std::invalid_argument("Not enough arguments");
    }
    name_ = argv[0];
    input_ = argv[1];
    output_ = argv[2];
    UnpackFilters(argc, argv);
}

Parser::~Parser() {
    for (auto filter : filters_) {
        delete filter;
    }
}

void Parser::UnpackFilters(int argc, char** s) {
    FilterDescription* desc = new FilterDescription;
    for (int i = 3; i < argc; ++i) {
        std::string c = s[i];
        if (c.empty()) {
            continue;
        }
        if (c[0] == '-') {
            if (!(desc->name).empty()) {
                filters_.push_back(desc);
                desc = new FilterDescription;
            }
            desc->name = c;
        } else {
            if (desc->name.empty()) {
                throw std::invalid_argument("Wrong order of function parameters");
            }
            desc->params.push_back(c);
        }
    }
    if (!(desc->name).empty()) {
        filters_.push_back(desc);
    }
}

std::string Parser::GetName() const {
    return name_;
}

std::string Parser::GetInput() const {
    return input_;
}

std::string Parser::GetOutput() const {
    return output_;
}

std::vector<FilterDescription*>& Parser::GetData() {
    return filters_;
}
