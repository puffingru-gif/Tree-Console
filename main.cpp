#include <iostream>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <string>

namespace fs = std::filesystem;

void draw_tree(const fs::path& path, const std::string& prefix)
{
    std::vector<fs::directory_entry> entries;
    try {
        for (const auto& entry : fs::directory_iterator(path)) {
            entries.push_back(entry);
        }
    } catch (...) {
        return;
    }

    std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) {
        return a.path().filename() < b.path().filename();
    });

    for (size_t i = 0; i < entries.size(); ++i) {
        const auto& entry = entries[i];

        bool is_last = (i == entries.size() - 1);

        std::cout << prefix;
        std::cout << (is_last ? "\\-- " : "|-- ");
        
        std::cout << entry.path().filename().string() << std::endl;

        if (entry.is_directory()) {

            std::string new_prefix = prefix + (is_last ? "    " : "|   ");
            
            draw_tree(entry.path(), new_prefix);
        }
    }
}

int main(int argc, char* argv[])
{
    std::string path_str = ".";

    if (argc > 1) {
        path_str = argv[1];
    }

    std::cout << "Folder structure for: " << path_str << "\n" << std::endl;

    if (fs::exists(path_str)) {
        draw_tree(path_str, "");
    } else {
        std::cout << "Error: Path not found!" << std::endl;
    }

    return 0;
}