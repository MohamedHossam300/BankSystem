
#pragma once

#include "../../Core/User.h"
#include "../Screen.h"
#include "FindUser.h"
#include <cctype>
#include <iostream>

using namespace std;

class DeleteUserScreen : protected Screen {
public:
  static void ShowDeleteUserScreen() {
    system("clear");
    Screen::_drawScreenHeader("Delete User");

    string UserName;
    bool flag = true;
    do {
      if (!flag) {
        cout << "This User is not Exists\n";
        flag = true;
      }

      cout << "Enter User Name: ";
      UserName = InputValidate::ReadString();
      flag = User::isUserExists(UserName);

    } while (!flag);

    User searshedUser = User::Find(UserName);
    cout << endl;

    FindUser::PrintUser(searshedUser);

    cout << "Are you sure that you want to Delete This User(y/n)\n";
    char c;
    cin >> c;
    if (tolower(c) == 'y')
      switch (searshedUser.Delete()) {
      case User::enSaveState::eSuccess:
        cout << "This account has been deleted successfully\n";
        break;
      case User::enSaveState::eAccountNotExists:
        cout << "This account not exists\n";
        break;
      default:
        break;
      }
    else
      cout << "Deleting procces has been canceled";

    Screen::_suspendScreen();
  }
};
