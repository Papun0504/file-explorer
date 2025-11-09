#pragma once

#include <string>
#include <vector>

struct Entry {
    std::string name;
    std::string path;
    bool isDirectory = false;
    uint64_t size = 0;
    std::string permissions; // e.g., "rwxr-xr--"
    std::string mtime; // human-readable
};

class FileManager {
public:
    FileManager();
    std::vector<Entry> list(const std::string &path, bool showHidden=false);
    bool changeDirectory(const std::string &path);
    std::string cwd() const;
    bool createFile(const std::string &path);
    bool createDirectory(const std::string &path);
    bool removePath(const std::string &path);
    bool copyFile(const std::string &src, const std::string &dst);
    bool movePath(const std::string &src, const std::string &dst);
    Entry statPath(const std::string &path);
};