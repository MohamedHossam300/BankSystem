#pragma once

#include "../../Core/User.h"
#include "../Screen.h"
#include <iostream>

using namespace std;

class FindUser : protected Screen {
public:
  static void PrintUser(User user) {
    cout << "First Name  : " << user.firstName() << '\n';
    cout << "Last Name   : " << user.lastName() << '\n';
    cout << "Full Name   : " << user.fullName() << '\n';
    cout << "Email       : " << user.email() << '\n';
    cout << "Phone       : " << user.phone() << '\n';
    cout << "User Name   : " << user.UserName() << '\n';
    cout << "Password    : " << user.Password() << '\n';
    cout << "Permissions : " << user.Permissions() << '\n';
  }

  static void showFindUserScreen() {
    system("clear");
    Screen::_drawScreenHeader("Find User");
    bool existsUserName = true;

    string UserName;

    cout << "Enter A User Name\n";
    UserName = InputValidate::ReadString();
    User searshedUser = User::Find(UserName);

    if (!searshedUser.isEmpty())
      PrintUser(searshedUser);
    else
      cout << "This User not exists\n";

    Screen::_suspendScreen();
  }
};
