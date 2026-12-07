#pragma once

#include <string>
#include <filesystem>
#include <cstddef>

namespace diskanalyzer::cli{
    struct Options{
        bool verbose{false};
        std::string category{"name"};
        std::size_t largest{0};
        std::size_t largestDirs{0};
        std::size_t depth{0};
        std::filesystem::path path{std::filesystem::current_path()};
        bool show_help{false};
        bool show_version{false};
    };

    int parse_options(int argc, char* argv[], Options& options);

    void print_help(const char* program);

    void print_version();
}
