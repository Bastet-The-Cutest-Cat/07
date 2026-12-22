#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <cstdint>

enum class HashType {
    CRC32,
    MD5
};

class FileInfo {
public:
    FileInfo(const std::string& path, uintmax_t size, size_t block_size, HashType hash_type);

    std::string getPath() const;

    std::string getBlockHash(size_t block_index);

    size_t getTotalBlocks() const;

private:
    std::string file_path_;                 // Путь к файлу
    uintmax_t file_size_;                   // Размер файла в байтах
    size_t block_size_;                     // Размер блока (S)
    HashType hash_type_;                    // Алгоритм (H)
    size_t total_blocks_;                   // Общее количество блоков

    std::vector<std::string> cached_hashes_;// Кэш уже прочитанных хешей
    std::ifstream file_stream_;             // Поток для чтения файла

    std::string computeHash(const std::vector<char>& buffer) const;
};
