#pragma once

#include "../Core/User.h"
#include "../Global.h"
#include "../Lib/InputValidate.h"
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

class Screen {
protected:
  static void _drawScreenHeader(string s, string sub_title = "") {
    cout << "========================================" << '\n';
    cout << setw(20 + (s.size() / 2)) << s << '\n';
    if (sub_title != "")
      cout << setw(20 + (sub_title.size() / 2)) << sub_title << '\n';
    cout << "========================================" << '\n';
    if (!CurrentUser.isEmpty())
      cout << "Username: " << CurrentUser.UserName() << "\n\n";
  }

  static int _choice(vector<string> arr) {
    for (int i = 0; i < arr.size(); i++)
      cout << "    [" << i + 1 << "] " << arr.at(i) << '\n';
    cout << "----------------------------------------\n";
    cout << "    choose what you want to do? [1-" << arr.size() << "]\n";
    return InputValidate::ReadNumberBetween<int>(1, arr.size());
  }

  static void _suspendScreen() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(numeric_limits<streamsize>::max(), '\n');
    std::cin.get();
  }

  static bool _CheckAccessRights(User::enPermissions Permission) {
    if (!CurrentUser.CheckPermissions(Permission)) {
      system("clear");
      cout << "Access Denied Contact your admin\n";
      _suspendScreen();
      return false;
    }

    return true;
  }
};
