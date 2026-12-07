#include "options.hpp"
#include "version.hpp"

#include <getopt.h>
#include <cstdint>
#include <iostream>
#include <charconv>
#include <cstring>

namespace diskanalyzer::cli{
    int parse_options(int argc, char* argv[], Options& options){
        static struct option long_options[] = {
            {"verbose", no_argument, nullptr, 'v'},
            {"sort", required_argument, nullptr, 's'},
            {"largest", optional_argument, nullptr, 'L'},
            {"largest-dirs", optional_argument, nullptr, 'D'},
            {"depth", required_argument, nullptr, 'd'},
            {"help", no_argument, nullptr, 'h'},
            {"version", no_argument, nullptr, 'V'},
            {nullptr, 0, nullptr, 0}
        };

        int opt;

        while((opt = getopt_long(argc, argv, "", long_options, nullptr)) != -1){
            switch(opt){
                case 'v':
                    options.verbose = true;
                    break;
                case 's':
                    options.category = optarg;
                    break;
                case 'L':
                    if(optarg){
                        const char* end = optarg + std::strlen(optarg);
                        const auto [ptr, ec] = std::from_chars(optarg, end, options.largest);

                        if(ec != std::errc{} || ptr != end || options.largest == 0){
                            std::cerr<<"--largest requires a positive integer"<<std::endl;
                            return 1;
                        }
                        break;
                    }
                    else{
                        options.largest = SIZE_MAX;
                        break;
                    }
                case 'D':
                    if(optarg){
                        const char* end = optarg + std::strlen(optarg);
                        const auto [ptr, ec] = std::from_chars(optarg, end, options.largestDirs);

                        if(ec != std::errc{} || ptr != end || options.largestDirs == 0){
                            std::cerr<<"--largest-dirs requires a positive integer"<<std::endl;
                            return 1;
                        }
                        break;
                    }
                    else{
                        options.largestDirs = SIZE_MAX;
                        break;
                    }
                case 'd':{
                             const char* end = optarg + std::strlen(optarg);
                             const auto [ptr, ec] = std::from_chars(optarg, end, options.depth);

                             if(ec != std::errc{} || ptr != end || options.depth == 0){
                                 std::cerr<<"--depth requires a positive integer"<<std::endl;
                                 return 1;
                             }
                             break;
                         }
                case 'h':
                         options.show_help = true;
                         return 0;
                case 'V':
                         options.show_version = true;
                         return 0;
                case '?':
                         std::cerr<<"Option not recognized. Use --help for more information"<<std::endl;
                         return 1;
            }
        }

        if(options.largest != 0 && options.largestDirs != 0){
            std::cerr<<"--largest and --largestDirs are mutually exclusive"<<std::endl;
            return 1;
        }

        if((options.largest != 0 || options.largestDirs != 0) && options.depth != 0){
            std::cerr<<"--depth can only be used in tree view"<<std::endl;
            return 1;
        }

        if(optind < argc){
            options.path = argv[optind];
        }

        return 0;
    }

    void print_help(const char* program) {
        std::cout
            <<"Usage: "<<program<<" [OPTIONS] [PATH]"<<std::endl<<std::endl
            <<"Options:"<<std::endl
            <<"  --verbose             Print full paths"<<std::endl
            <<"  --sort=ORDER          Sort tree by name or size"<<std::endl
            <<"  --largest[=N]         Show the N largest files; bare flag shows all"<<std::endl
            <<"  --largest-dirs[=N]    Show the N largest direct subdirectories; bare flag shows all"<<std::endl
            <<"  --depth=N             Limit displayed tree depth"<<std::endl
            <<"  --help                Show this help"<<std::endl
            <<"  --version             Show program version"<<std::endl;
    }

    void print_version(){
        std::cout<<"DiskAnalyzer "<<DISK_ANALYZER_VERSION<<std::endl;
    }
}
