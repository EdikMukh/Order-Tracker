#include "string_utils.h"

#include <regex>
#include <string>

using namespace std;

std::string trim(const std::string &str)
{
    return std::regex_replace(str, std::regex(R"(^\s+|\s+$)"), "");
};