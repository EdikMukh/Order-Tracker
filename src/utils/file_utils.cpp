#include "file_utils.h"
#include <fstream>


std::optional<std::vector<std::string>> read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open())
        return std::nullopt;

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line))
        lines.push_back(std::move(line));

    if (file.bad())
        return std::nullopt;

    return lines;
}

bool append_to_file(const std::string& path, const std::string& text) {
    std::ofstream file(path, std::ios::app);
    if (!file.is_open())
        return false;

    file << text << '\n';
    return file.good();
}

bool overwrite_file(const std::string& path, const std::string& text) {
    std::ofstream file(path, std::ios::trunc);
    if (!file.is_open())
        return false;

    file << text;
    return file.good();
}