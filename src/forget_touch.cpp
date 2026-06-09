#include <iostream>
#include <ctime>
#include <sstream>
#include <string>

void what_time(){
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    std::string current_time = std::asctime(localTime);
    std::istringstream isst(timeStr);
    std:: wday, month, year;
    int day, hour, min, sec;

    iss >> wday >> month >> day >> hour >> min >> sec >> year;
}

int main(){
    what_time();
    return 0;
}
