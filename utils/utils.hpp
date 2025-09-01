#ifndef UTILS_HPP
#define UTILS_HPP

bool read_num_secure(int &num);
bool read_num_secure(double &num);
bool read_num_secure(float &num);

void std_flush();
void trim_start_end(std::string &str);
void remove_char(std::string &str, const char c);

#endif
