#include "file_explorer.h"
#include "console_ui.h"
#include <iostream>
#include <sstream>

int main() {
    FileManager fm;
    ConsoleUI ui;
    std::string cwd = std::filesystem::current_path().string();
    while (true) {
        std::string line = ui.prompt(cwd);
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string cmd; iss >> cmd;
        if (cmd=="exit") break;
        else if (cmd=="ls") {
            bool showHidden = false;
            std::vector<Entry> list = fm.list(cwd, showHidden);
            ui.showListing(list);
        } else if (cmd=="pwd") {
            ui.showMessage(cwd);
        } else if (cmd=="cd") {
            std::string arg; iss >> arg;
            if (arg.empty()) arg = std::getenv("HOME");
            if (fm.changeDirectory(arg)) cwd = std::filesystem::current_path().string();
            else ui.showMessage("cd failed");
        }
        // ... other commands: touch, mkdir, rm, cp, mv, stat, help
    }
    return 0;
}