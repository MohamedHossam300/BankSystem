#pragma once

#include <ctime>
#include <iostream>

using namespace std;

class TimeLib {
private:
  short _hour, _min, _sec;

public:
  TimeLib() {
    time_t t = time(0);
    tm *now = localtime(&t);

    _hour = now->tm_hour;
    _min = now->tm_min;
    _sec = now->tm_sec;
  }

  string toString() {
    return to_string(_hour) + ':' + to_string(_min) + ':' + to_string(_sec);
  };
};
