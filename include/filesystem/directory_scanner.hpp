#pragma once

#include "directory_node.hpp"
#include "scan_result.hpp"

#include <filesystem>

namespace diskanalyzer::filesystem{
    class DirectoryScanner{
        private:
            void add_error(const std::filesystem::path& path, const std::error_code& code, ScanResult& result) const;
            void scan_directory(const std::filesystem::path& path, DirectoryNode& node, ScanResult& result) const;

        public:
            ScanResult scan(const std::filesystem::path& root) const;
    };
}
