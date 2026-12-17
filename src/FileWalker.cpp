#include "FileWalker.h"
#include <system_error>

namespace fs = std::filesystem;

static bool matchesExclude(const fs::path& p, const std::string& excl) {
    std::string pathStr = p.generic_string();
    std::string normExcl = fs::path(excl).generic_string();
    if (normExcl.empty()) return false;
    if (normExcl.back() == '/') {
        return pathStr.find(normExcl) != std::string::npos;
    }
    for (const auto& part : p) {
        if (part.string() == normExcl) return true;
    }
    return pathStr.find(normExcl) != std::string::npos;
}

std::vector<fs::path> FileWalker::collect(const fs::path& root,
                                          const std::vector<std::string>& exts,
                                          const std::vector<std::string>& excludes) {
    std::vector<fs::path> out;
    std::error_code ec;
    if (!fs::exists(root, ec)) return out;

    try {
        for (const auto& p : fs::recursive_directory_iterator(root, fs::directory_options::skip_permission_denied)) {
            if (!p.is_regular_file(ec)) continue;

            bool skip = false;
            for (const auto& e : excludes) {
                if (matchesExclude(p.path(), e)) { skip = true; break; }
            }
            if (skip) continue;

            for (const auto& e : exts) {
                if (p.path().extension() == e) {
                    out.push_back(p.path());
                    break;
                }
            }
        }
    } catch (const fs::filesystem_error&) {
       
    }
    return out;
}