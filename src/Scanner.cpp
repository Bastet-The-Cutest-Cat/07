#include "Scanner.h"
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <iostream>
#include <map>
#include <regex>

namespace fs = boost::filesystem;

Scanner::Scanner(const ScanConfig& config) : config_(config) {}

void Scanner::run() {
    std::vector<FileInfo> all_files;

    for (const auto& dir : config_.include_dirs) {
        if (fs::exists(dir) && fs::is_directory(dir)) {
            collectFiles(dir, 0, all_files);
        }
    }

    std::map<uintmax_t, std::vector<FileInfo>> files_by_size;
    for (auto& file : all_files) {
        uintmax_t size = fs::file_size(file.getPath());
        files_by_size[size].push_back(std::move(file));
    }

    bool first_group_printed = true;

    for (auto& pair : files_by_size) {
        auto& group = pair.second;
        if (group.size() < 2) {
            continue;
        }

        std::vector<bool> visited(group.size(), false);

        for (size_t i = 0; i < group.size(); ++i) {
            if (visited[i]) continue;

            std::vector<std::string> duplicates;
            duplicates.push_back(group[i].getPath());

            for (size_t j = i + 1; j < group.size(); ++j) {
                if (visited[j]) continue;

                if (areFilesEqual(group[i], group[j])) {
                    visited[j] = true;
                    duplicates.push_back(group[j].getPath());
                }
            }

            if (duplicates.size() > 1) {
                if (!first_group_printed) {
                    std::cout << "\n";
                }
                first_group_printed = false;

                for (const auto& dup_path : duplicates) {
                    std::cout << dup_path << "\n";
                }
            }
        }
    }
}

void Scanner::collectFiles(const std::string& current_dir, int current_level, std::vector<FileInfo>& files) {
    if (isExcluded(current_dir)) {
        return;
    }

    for (fs::directory_iterator it(current_dir); it != fs::directory_iterator(); ++it) {
        const fs::path& p = it->path();

        if (fs::is_directory(p)) {
            if (current_level < config_.scan_level) {
                collectFiles(p.string(), current_level + 1, files);
            }
        } else if (fs::is_regular_file(p)) {
            uintmax_t size = fs::file_size(p);
            if (size >= config_.min_size && matchesMasks(p.filename().string())) {
                files.emplace_back(fs::canonical(p).string(), size, config_.block_size, config_.hash_type);
            }
        }
    }
}

bool Scanner::isExcluded(const std::string& dir_path) const {
    fs::path canon_dir = fs::weakly_canonical(dir_path);
    for (const auto& ex : config_.exclude_dirs) {
        if (canon_dir == fs::weakly_canonical(ex)) {
            return true;
        }
    }
    return false;
}

bool Scanner::matchesMasks(const std::string& filename) const {
    if (config_.file_masks.empty()) {
        return true;
    }

    std::string lower_name = boost::algorithm::to_lower_copy(filename);

    for (const auto& mask : config_.file_masks) {
        std::string lower_mask = boost::algorithm::to_lower_copy(mask);
        std::string regex_str;
        for (char c : lower_mask) {
            if (c == '*') regex_str += ".*";
            else if (c == '?') regex_str += ".";
            else if (std::ispunct(c)) {
                regex_str += '\\';
                regex_str += c;
            } else {
                regex_str += c;
            }
        }

        std::regex re(regex_str);
        if (std::regex_match(lower_name, re)) {
            return true;
        }
    }
    return false;
}

bool Scanner::areFilesEqual(FileInfo& file1, FileInfo& file2) const {
    size_t blocks = file1.getTotalBlocks();

    for (size_t b = 0; b < blocks; ++b) {
        if (file1.getBlockHash(b) != file2.getBlockHash(b)) {
            return false;
        }
    }
    return true;
}
