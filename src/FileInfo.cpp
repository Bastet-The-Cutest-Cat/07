#include "FileInfo.h"
#include <boost/crc.hpp>
#include <boost/uuid/detail/md5.hpp>
#include <sstream>
#include <iomanip>

FileInfo::FileInfo(const std::string& path, uintmax_t size, size_t block_size, HashType hash_type)
    : file_path_(path), file_size_(size), block_size_(block_size), hash_type_(hash_type) {
    total_blocks_ = (file_size_ + block_size_ - 1) / block_size_;
}

std::string FileInfo::getPath() const {
    return file_path_;
}

size_t FileInfo::getTotalBlocks() const {
    return total_blocks_;
}

std::string FileInfo::getBlockHash(size_t block_index) {
    if (block_index < cached_hashes_.size()) {
        return cached_hashes_[block_index];
    }

    if (!file_stream_.is_open()) {
        file_stream_.open(file_path_, std::ios::binary);
    }

    while (cached_hashes_.size() <= block_index) {
        std::vector<char> buffer(block_size_, '\0');

        if (file_stream_.is_open() && !file_stream_.eof()) {
            file_stream_.read(buffer.data(), block_size_);
        }

        std::string hash = computeHash(buffer);
        cached_hashes_.push_back(hash);

        if (cached_hashes_.size() == total_blocks_ && file_stream_.is_open()) {
            file_stream_.close();
        }
    }

    return cached_hashes_[block_index];
}

std::string FileInfo::computeHash(const std::vector<char>& buffer) const {
    if (hash_type_ == HashType::CRC32) {
        boost::crc_32_type result;
        result.process_bytes(buffer.data(), buffer.size());
        return std::to_string(result.checksum());
    } else {
        boost::uuids::detail::md5 hash;
        boost::uuids::detail::md5::digest_type digest;

        hash.process_bytes(buffer.data(), buffer.size());
        hash.get_digest(digest);

        std::ostringstream oss;
        for (int i = 0; i < 4; ++i) {
            oss << std::hex << std::setw(8) << std::setfill('0') << digest[i];
        }
        return oss.str();
    }
}
