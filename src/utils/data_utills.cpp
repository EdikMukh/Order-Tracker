#include <format>
#include <chrono>
#include "data_utills.h"

using namespace std;

string data_to_string(time_t unix_time, bool is_full)
{
    chrono::sys_seconds tp{chrono::seconds{unix_time}};
    return is_full ? format("{:%Y.%m.%d %H:%M}", tp) : format("{:%Y.%m.%d}", tp);
}
