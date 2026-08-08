#pragma once

#include "../../Core/User.h"
#include "../Screen.h"
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

class ListUsersScreen : protected Screen {
private:
  static void _printUserRecord(User user) {
    cout << " " << setw(15) << user.UserName() << " | " << setw(21)
         << user.fullName() << " | " << setw(12) << user.phone() << " | "
         << setw(18) << user.email() << " | " << setw(10) << user.Password()
         << " | " << setw(8) << user.Permissions() << '\n';
  }

public:
  static void ShowUserListScreen() {
    vector<User> vUser = User::ListUsers();
    system("clear");

    Screen::_drawScreenHeader("List Users",
                              "(" + to_string(vUser.size()) + ") User" +
                                  ((vUser.size() > 1) ? "s" : ""));

    cout << "__________________________________________________________________"
            "______________________________________\n";
    cout << "| Account Number | User Name             | Phone        | Email   "
            "    "
            "       | Password   | Permissions     \n";
    cout << "__________________________________________________________________"
            "______________________________________\n";

    for (User &c : vUser)
      _printUserRecord(c);

    cout << "__________________________________________________________________"
            "______________________________________\n";

    Screen::_suspendScreen();
  }
};
