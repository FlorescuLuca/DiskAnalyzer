#pragma once

#include "file_metadata.hpp"

#include <vector>
#include <filesystem>
#include <utility>

namespace diskanalyzer::filesystem{
    struct DirectoryNode{
        std::filesystem::path path;
        std::uintmax_t size{0};
        std::vector<DirectoryNode> children;
        std::vector<FileMetadata> files;
        
        DirectoryNode() {}
        DirectoryNode(std::filesystem::path path) : path(std::move(path)) {} 
    };
}
