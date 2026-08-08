#pragma once

#include <ctime>
#include <iostream>
#include <string>

using namespace std;

class Date {
private:
  short _year, _month, _day;

public:
  Date() {
    time_t t = time(0);
    tm *now = localtime(&t);

    _year = now->tm_year + 1900;
    _month = now->tm_mon + 1;
    _day = now->tm_mday;
  }

  short Year() { return _year; }
  short Month() { return _month; }
  short Day() { return _day; }

  string toString() {
    return to_string(_day) + '/' + to_string(_month) + '/' + to_string(_year);
  };
};
