#pragma once
#include <filesystem>
#include <string>
#include <vector>

class FileWalker {
public:
    static std::vector<std::filesystem::path> collect(
        const std::filesystem::path& root,
        const std::vector<std::string>& exts,
        const std::vector<std::string>& excludes);
};