#pragma once

#include "FileInfo.h"
#include <vector>
#include <string>

// Структура для удобной передачи всех настроек из main
struct ScanConfig {
    std::vector<std::string> include_dirs;
    std::vector<std::string> exclude_dirs;
    int scan_level = 0;
    uintmax_t min_size = 2; // По умолчанию строго больше 1 байта (то есть от 2 байт)
    std::vector<std::string> file_masks;
    size_t block_size = 1024;
    HashType hash_type = HashType::CRC32;
};

class Scanner {
public:
    explicit Scanner(const ScanConfig& config);

    // Главный метод: сканирует папки, находит дубликаты и печатает их
    void run();

private:
    ScanConfig config_;

    // Рекурсивный обход директорий с учётом глубины и исключений
    void collectFiles(const std::string& current_dir, int current_level, std::vector<FileInfo>& files);

    // Проверка, подходит ли имя файла под заданные маски (без учёта регистра)
    bool matchesMasks(const std::string& filename) const;

    // Проверка, не находится ли папка в списке исключений
    bool isExcluded(const std::string& dir_path) const;

    // Сравнение двух файлов поблочно
    bool areFilesEqual(FileInfo& file1, FileInfo& file2) const;
};
