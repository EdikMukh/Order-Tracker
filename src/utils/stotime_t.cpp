#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

#include "stotime_t.h"
using namespace std;

time_t stotime_t(const string &date)
{
    tm tm = {};
    istringstream ss(date);
    ss >> get_time(&tm, "%Y.%m.%d");
    if (ss.fail())
        throw runtime_error("Невірний формат дати");
    tm.tm_isdst = -1;
    return mktime(&tm);
}