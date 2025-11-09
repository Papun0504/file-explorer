#include "console_ui.h"
#include <iostream>

void ConsoleUI::showListing(const std::vector<Entry> &entries) {
    for (const auto &e : entries) {
        std::cout << (e.isDirectory ? "[D] " : "[F] ") << e.name;
        if (!e.isDirectory) std::cout << " (" << e.size << " bytes)";
        std::cout << "\n";
    }
}

void ConsoleUI::showMessage(const std::string &msg) {
    std::cout << msg << std::endl;
}

std::string ConsoleUI::prompt(const std::string &cwd) {
    std::string input;
    std::cout << cwd << " $ ";
    std::getline(std::cin, input);
    return input;
}