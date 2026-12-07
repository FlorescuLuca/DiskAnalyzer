#include "report.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace diskanalyzer::cli{
    std::uintmax_t size_of(const diskanalyzer::filesystem::DirectoryNode& dir){
        return dir.size;
    }

    std::uintmax_t size_of(const diskanalyzer::filesystem::FileMetadata& file){
        return file.size.value_or(0);
    }

    template <typename T>
    void sort_largest_first(std::vector<T>& items){
        std::sort(items.begin(), items.end(),
                [](const auto& a, const auto& b){
                    return size_of(a) > size_of(b);
                });
    }

    std::string format_size(uintmax_t bytes){
        std::vector<std::string> units{"B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB"};

        if(bytes < 1024){
            return std::to_string(bytes) + " B";
        }

        std::size_t unit = 0;
        double size = static_cast<double>(bytes);

        while(size >= 1024.00 && unit + 1 < units.size()){
            size /= 1024.00;
            unit ++;
        }

        std::ostringstream output;
        output<<std::fixed<<std::setprecision(1)<<size<<' '<<units[unit];

        return output.str();
    }

    std::string path_to_name(const std::filesystem::path& path){
        auto name = path.filename();

        if(name.empty()){
            name = path.parent_path().filename();
        }

        if(name.empty()){
            return path.root_path().string();
        }

        return name.string();
    }

    std::string strip_root(const std::filesystem::path& path, const std::filesystem::path& root){
        return path.string().erase(0, root.string().length());
    }

    template <typename T>
    void keep_first(std::vector<T>& items, size_t count){
        if(items.size() > count){
            items.erase(items.begin() + count, items.end());
        }
    }

    template <typename T>
    void print_largest(const std::vector<T>& items, const std::filesystem::path& root){
        for(const auto& item : items){
            std::cout<<strip_root(item.path, root)<<"  "<<format_size(size_of(item))<<std::endl;
        }
    }

    void sort_by_name(diskanalyzer::filesystem::DirectoryNode& root){
        std::sort(root.children.begin(), root.children.end(),
                [](const auto& a, const auto& b){
                    return path_to_name(a.path) < path_to_name(b.path);
                });
        std::sort(root.files.begin(), root.files.end(),
                [](const auto& a, const auto& b){
                    return path_to_name(a.path) < path_to_name(b.path);
                });

        for(auto& child : root.children){
            sort_by_name(child);
        }
    }

    void sort_by_size(diskanalyzer::filesystem::DirectoryNode& root){
        sort_largest_first(root.children);
        sort_largest_first(root.files);

        for(auto& child : root.children){
            sort_by_size(child);
        }
    }

    void sort(diskanalyzer::filesystem::DirectoryNode& root, std::string category){
        if(category != "name" && category != "size"){
            std::cerr<<"Sort category not recognized. Defaulting to name."<<std::endl;
            category = "name";
        }

        if(category == "name"){
            sort_by_name(root);
        }

        if(category == "size"){
            sort_by_size(root);
        }
    }

    void print_tree(const diskanalyzer::filesystem::DirectoryNode& root, int indent, bool verbose, size_t maxDepth, size_t depthIndex){
        int directories = root.children.size();
        int files = root.files.size();

        if(verbose) std::cout<<root.path<<" ";
        else std::cout<<path_to_name(root.path)<<" ";

        std::cout<<format_size(root.size)<<std::endl;

        if(directories == 0 && files == 0){
            return;
        }

        for(int i = 0; i < directories; i ++){
            if(depthIndex < maxDepth){
                for(int j = 0; j < indent; j ++){
                    std::cout<<"    ";
                }

                print_tree(root.children[i], indent + 1, verbose, maxDepth, depthIndex + 1);
            }
        }

        for(int i = 0; i < files; i ++){
            for(int j = 0; j < indent; j ++){
                std::cout<<"    ";
            }

            if(verbose) std::cout<<root.files[i].path<<" ";
            else std::cout<<path_to_name(root.files[i].path)<<" ";

            std::cout<<format_size(root.files[i].size.value_or(0))<<std::endl;
        }
    }

    void find_files(const diskanalyzer::filesystem::DirectoryNode& root, std::vector<diskanalyzer::filesystem::FileMetadata>& files){
        for(const auto& file : root.files){
            files.push_back(file);
        }

        for(const auto& child : root.children){
            find_files(child, files);
        }
    }

    void print_report(diskanalyzer::filesystem::ScanResult& result, Options& options){
        if(!result.errors.empty()){
            std::cout<<"Ran into some errors"<<std::endl;

            int errorCount = result.errors.size();

            for(int i = 0; i < errorCount; i ++){
                std::cerr<<result.errors[i].path<<" - "<<result.errors[i].code.message()<<std::endl;
            }
        }

        if(options.largest == 0 && options.largestDirs == 0){
            if(options.depth == 0) options.depth = SIZE_MAX;

            sort(result.root, options.category);

            print_tree(result.root, 1, options.verbose, options.depth, 1);
        }
        else if(options.largest != 0){
            std::vector<diskanalyzer::filesystem::FileMetadata> files;

            find_files(result.root, files);
            sort_largest_first(files);
            keep_first(files, options.largest);

            print_largest(files, result.root.path);
        }
        else if(options.largestDirs != 0){
            sort_largest_first(result.root.children);
            keep_first(result.root.children, options.largestDirs);

            print_largest(result.root.children, result.root.path);
        }
    }
}
