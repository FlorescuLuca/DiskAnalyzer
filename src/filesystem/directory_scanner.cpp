#include "directory_scanner.hpp"

#include <utility>
#include <system_error>

namespace diskanalyzer::filesystem{
    void DirectoryScanner::add_error(const std::filesystem::path& path, const std::error_code& errorCode, ScanResult& result) const {
        ScanError error;
        
        error.path = path;
        error.code = errorCode;

        result.errors.push_back(error);
    }

    void DirectoryScanner::scan_directory(const std::filesystem::path& path, DirectoryNode& node, ScanResult& result) const {
        std::error_code ec;

        const auto status = std::filesystem::symlink_status(path, ec);

        if(ec){
            add_error(path, ec, result);
            return;
        }

        if(std::filesystem::is_symlink(status)){
            return;
        }

        if(!std::filesystem::exists(status)){
            add_error(path, std::make_error_code(std::errc::no_such_file_or_directory), result);
            return;
        }

        if(!std::filesystem::is_directory(status)){
            add_error(path, std::make_error_code(std::errc::not_a_directory), result);
            return;
        }

        std::filesystem::directory_iterator it(path, ec);

        if(ec){
            add_error(path, ec, result);
            return;
        }

        const std::filesystem::directory_iterator end;

        while(it != end){
            const std::filesystem::directory_entry entry = *it;
            const std::filesystem::path entryPath = entry.path();

            const std::filesystem::file_status status = entry.symlink_status(ec);
            if(ec){
                add_error(entryPath, ec, result);
            } else if(std::filesystem::is_symlink(status)){
                it.increment(ec);
                if(ec){
                    add_error(path, ec, result);
                    break;
                }
                continue;
            } else if(std::filesystem::is_directory(status)){
                DirectoryNode child(entryPath);

                scan_directory(entryPath, child, result);

                node.children.push_back(std::move(child));
                node.size += child.size;
            } else if(std::filesystem::is_regular_file(status)){
                FileMetadata file;

                file.path = entryPath;

                std::uintmax_t fileSize = entry.file_size(ec);
                if(ec) add_error(entryPath, ec, result);
                else{
                    file.size = fileSize;
                    node.size += fileSize;
                }

                file.status = status;

                node.files.push_back(file);
            }

            it.increment(ec);
            if(ec){
                add_error(path, ec, result);
                break;
            }
        }
    }

    ScanResult DirectoryScanner::scan(const std::filesystem::path& rootPath) const {
        ScanResult result(rootPath);

        scan_directory(result.root.path, result.root, result);

        return result;
    }
}
