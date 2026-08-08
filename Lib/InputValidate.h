#pragma Once

#include <iostream>
#include <limits>
#include <string>

using namespace std;

class InputValidate {
public:
  template <typename T> static bool IsNumberBetween(T number, T start, T end) {
    return (number >= start) && (number <= end);
  };

  template <typename T>
  static T ReadNumber(string errormsg = "Invalid Number, Enter Again") {
    T n;
    while (!(cin >> n)) {
      cout << errormsg << '\n';
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return n;
  }

  template <typename T>
  static T ReadNumberBetween(T start, T end,
                             string errormsg = "Invalid Number, Enter Again") {
    bool flag = true;
    T n;
    do {
      n = ReadNumber<T>(errormsg);
      flag = IsNumberBetween<T>(n, start, end);

      if (!flag)
        cout << '\n' << errormsg << '\n';
    } while (!flag);

    return n;
  }

  static string ReadString() {
    string s;
    getline(cin >> ws, s);
    return s;
  }
};
