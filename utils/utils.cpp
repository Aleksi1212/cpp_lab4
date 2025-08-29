#include <iostream>
#include <limits>
#include "utils.hpp"

using namespace std;

template <typename T>
bool read_num_secure_helper(T &num)
{
    cin >> num;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

bool read_num_secure(int &num)    { return read_num_secure_helper(num); }
bool read_num_secure(double &num) { return read_num_secure_helper(num); }
bool read_num_secure(float &num)  { return read_num_secure_helper(num); }
