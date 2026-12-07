#pragma once

#include <filesystem>
#include <cstdint>
#include <optional>

namespace diskanalyzer::filesystem{
    struct FileMetadata{
        std::filesystem::path path;
        std::optional<std::uintmax_t> size;
        std::filesystem::file_status status;
    };
}
