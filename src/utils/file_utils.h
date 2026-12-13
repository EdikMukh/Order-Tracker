#pragma once

#include <string>
#include <vector>
#include <optional>

std::optional<std::vector<std::string>> read_file(const std::string& path);
bool append_to_file(const std::string& path, const std::string& text);
bool overwrite_file(const std::string& path, const std::string& text);