#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include "utils.hpp"

using namespace std;

void std_flush()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void trim_start_end(string &str)
{
    str.erase(str.begin(), std::find_if_not(str.begin(), str.end(), ::isspace));
    str.erase(std::find_if_not(str.rbegin(), str.rend(), ::isspace).base(), str.end());
}

void remove_char(string &str, const char c)
{
    str.erase(std::remove(str.begin(), str.end(), c), str.end());
}

template <typename T_num>
bool read_num_secure_helper(T_num &num)
{
    cin >> num;
    if (cin.fail()) {
        std_flush();
        return false;
    }
    std_flush();

    return true;
}

bool read_num_secure(int &num)    { return read_num_secure_helper(num); }
bool read_num_secure(double &num) { return read_num_secure_helper(num); }
bool read_num_secure(float &num)  { return read_num_secure_helper(num); }


