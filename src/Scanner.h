#pragma once

#include "FileInfo.h"
#include <vector>
#include <string>

struct ScanConfig {
    std::vector<std::string> include_dirs;
    std::vector<std::string> exclude_dirs;
    int scan_level = 0;
    uintmax_t min_size = 2;
    std::vector<std::string> file_masks;
    size_t block_size = 1024;
    HashType hash_type = HashType::CRC32;
};

class Scanner {
public:
    explicit Scanner(const ScanConfig& config);

    void run();

private:
    ScanConfig config_;

    void collectFiles(const std::string& current_dir, int current_level, std::vector<FileInfo>& files);

    bool matchesMasks(const std::string& filename) const;

    bool isExcluded(const std::string& dir_path) const;

    bool areFilesEqual(FileInfo& file1, FileInfo& file2) const;
};
