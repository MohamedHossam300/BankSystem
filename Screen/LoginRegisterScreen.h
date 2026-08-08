#pragma once

#include "../Core/Client.h"
#include "Screen.h"
#include <iostream>

using namespace std;

class LoginRegisterScreen : protected Screen {
private:
  static void _printLoginRegisterRecord(User::stRegisterLoginRecord &record) {
    cout << " " << setw(19) << record.DateAndTime << " | " << setw(21)
         << record.userName << " | " << setw(12) << record.Permissions << '\n';
  }

public:
  static void ShowLoginRegisterScreen() {
    vector<User::stRegisterLoginRecord> vRecords =
        User::getAllRegisterLoginRecords();
    system("clear");

    Screen::_drawScreenHeader("Show All Registers List",
                              "(" + to_string(vRecords.size()) + ") Record" +
                                  ((vRecords.size() > 1) ? "s" : ""));

    cout << "___________________________________________________________\n";
    cout << "| Date / Time        | User Name             | Permissions \n";
    cout << "___________________________________________________________\n";

    for (User::stRegisterLoginRecord &record : vRecords) {
      _printLoginRegisterRecord(record);
    }
    cout << "___________________________________________________________\n";
    Screen::_suspendScreen();
  }
};
