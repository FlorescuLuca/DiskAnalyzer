#include "directory_scanner.hpp"
#include "scan_result.hpp"
#include "options.hpp"
#include "report.hpp"

#include <getopt.h>

int main(int argc, char* argv[]){

    diskanalyzer::cli::Options options;
    int status = diskanalyzer::cli::parse_options(argc, argv, options);
    if(status) return status;

    if(options.show_help){
        diskanalyzer::cli::print_help(argv[0]);
        return 0;
    }
    if(options.show_version){
        diskanalyzer::cli::print_version();
        return 0;
    }

    diskanalyzer::filesystem::ScanResult result;
    diskanalyzer::filesystem::DirectoryScanner scanner;

    result = scanner.scan(options.path);

    diskanalyzer::cli::print_report(result, options);

    return 0;
}
