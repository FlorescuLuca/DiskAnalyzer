#pragma once

#include "directory_node.hpp"

#include <system_error>
#include <vector>

namespace diskanalyzer::filesystem{
    struct ScanError{
        std::filesystem::path path;
        std::error_code code;
    };

    struct ScanResult{
        DirectoryNode root;
        std::vector<ScanError> errors;

        ScanResult() {}
        ScanResult(const std::filesystem::path& rootPath) : root(rootPath) {}
    };
}
