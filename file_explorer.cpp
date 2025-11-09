#include "file_explorer.h"
#include <filesystem>
#include <iostream>
#include <fstream>
#include <chrono>

namespace fs = std::filesystem;

FileManager::FileManager() {
    // constructor (could initialize cwd)
}

std::vector<Entry> FileManager::list(const std::string &path, bool showHidden) {
    std::vector<Entry> out;
    try {
        for (auto &p : fs::directory_iterator(path)) {
            Entry e;
            e.path = p.path().string();
            e.name = p.path().filename().string();
            e.isDirectory = fs::is_directory(p.path());
            e.size = fs::is_regular_file(p.path()) ? fs::file_size(p.path()) : 0;
            // Permissions and mtime simplified for basic level
            e.permissions = (fs::status(p.path()).permissions() & fs::perms::owner_read) ? "r" : "-";
            auto ftime = fs::last_write_time(p.path());
            auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
                ftime - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
            std::time_t cftime = std::chrono::system_clock::to_time_t(sctp);
            e.mtime = std::ctime(&cftime);
            if (!showHidden && e.name.size() && e.name[0]=='.') continue;
            out.push_back(e);
        }
    } catch (const std::exception &ex) {
        std::cerr << "Error listing directory: " << ex.what() << std::endl;
    }
    return out;
}

bool FileManager::createFile(const std::string &path) {
    std::ofstream ofs(path);
    if (!ofs) return false;
    ofs.close();
    return true;
}

bool FileManager::createDirectory(const std::string &path) {
    try {
        return fs::create_directory(path);
    } catch (...) {
        return false;
    }
}

bool FileManager::removePath(const std::string &path) {
    try {
        return fs::remove_all(path) > 0;
    } catch (...) {
        return false;
    }
}

bool FileManager::copyFile(const std::string &src, const std::string &dst) {
    try {
        fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
        return true;
    } catch (...) { return false; }
}

bool FileManager::movePath(const std::string &src, const std::string &dst) {
    try {
        fs::rename(src, dst);
        return true;
    } catch (...) { return false; }
}
