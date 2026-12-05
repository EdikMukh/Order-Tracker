#include <format>
#include <chrono>
#include "data_utills.h"

using namespace std; 

string data_to_string(time_t unix_time){
    chrono::sys_seconds tp{chrono::seconds{unix_time}};
    string s = format("{:%Y-%m-%d %H:%M}", tp);
    return s;
}


 