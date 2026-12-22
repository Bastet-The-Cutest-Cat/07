#include "Scanner.h"
#include <boost/program_options.hpp>
#include <iostream>

namespace po = boost::program_options;

int main(int argc, char* argv[]) {
    try {
        ScanConfig config;
        std::string hash_algo;
        uintmax_t min_file_size = 1;

        po::options_description desc("bayan utility options");
        desc.add_options()
            ("help,h", "Show help message")
            ("include,i", po::value<std::vector<std::string>>(&config.include_dirs)->multitoken()->required(),
                "Directories to scan (required, multiple allowed)")
            ("exclude,e", po::value<std::vector<std::string>>(&config.exclude_dirs)->multitoken(),
                "Directories to exclude from scanning")
            ("level,l", po::value<int>(&config.scan_level)->default_value(0),
                "Scan depth level (0 - specified directory only, no subdirectories)")
            ("min-size,m", po::value<uintmax_t>(&min_file_size)->default_value(1),
                "Minimum file size in bytes (by default checks files > 1 byte)")
            ("mask,f", po::value<std::vector<std::string>>(&config.file_masks)->multitoken(),
                "Case-insensitive filename masks (e.g., *.txt *.cpp)")
            ("block-size,s", po::value<size_t>(&config.block_size)->default_value(1024),
                "Read block size in bytes (S)")
            ("hash,a", po::value<std::string>(&hash_algo)->default_value("crc32"),
                "Hashing algorithm: crc32 or md5 (H)");

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);

        if (vm.count("help")) {
            std::cout << desc << "\n";
            return 0;
        }

        po::notify(vm);

        if (vm["min-size"].defaulted()) {
            config.min_size = 2;
        } else {
            config.min_size = min_file_size;
        }

        if (config.block_size == 0) {
            std::cerr << "Error: block size must be greater than 0 bytes.\n";
            return 1;
        }

        if (hash_algo == "crc32") {
            config.hash_type = HashType::CRC32;
        } else if (hash_algo == "md5") {
            config.hash_type = HashType::MD5;
        } else {
            std::cerr << "Error: unknown hashing algorithm '" << hash_algo
                      << "'. Available options: crc32 or md5.\n";
            return 1;
        }

        Scanner scanner(config);
        scanner.run();

    } catch (const po::required_option& e) {
        std::cerr << "Startup error: missing required option (" << e.get_option_name() << ").\n";
        std::cerr << "Use --help (-h) to view available options.\n";
        return 1;
    } catch (const po::unknown_option& e) {
        std::cerr << "Startup error: unknown option (" << e.get_option_name() << ").\n";
        std::cerr << "Use --help (-h) to view available options.\n";
        return 1;
    } catch (const po::error& e) {
        std::cerr << "Command line argument error: " << e.what() << "\n";
        std::cerr << "Use --help (-h) to view available options.\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Critical error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
