#pragma once

#include "scan_result.hpp"
#include "options.hpp"

namespace diskanalyzer::cli{
    void print_report(diskanalyzer::filesystem::ScanResult& result, Options& options);
}
