#pragma once
#include <vector>
#include "file_explorer.h"

class ConsoleUI {
public:
    void showListing(const std::vector<Entry> &entries);
    void showMessage(const std::string &msg);
    std::string prompt(const std::string &cwd);
};