#include <format>
#include <chrono>
#include "data_utills.h"

using namespace std;

string data_to_string(time_t unix_time, bool is_full)
{
    chrono::sys_seconds tp{chrono::seconds{unix_time}};

    auto localTime = chrono::zoned_time{
        chrono::current_zone(), tp};
    return is_full ? format("{:%Y.%m.%d %H:%M}", localTime) : format("{:%Y.%m.%d}", localTime);
}
