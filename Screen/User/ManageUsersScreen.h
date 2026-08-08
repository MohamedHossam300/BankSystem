#pragma once

#include "../Screen.h"
#include "AddNewUserScreen.h"
#include "DeleteUserScreen.h"
#include "FindUser.h"
#include "ListUsersScreen.h"
#include "UpdateUserScreen.h"
#include <iostream>

using namespace std;

class ManageUsesrsScreen : protected Screen {
private:
  enum enChoice {
    eListUsers = 1,
    eAddNewUser = 2,
    eDeleteUser = 3,
    eUpdateUser = 4,
    eFindUser = 5,
    eMainMenu = 6
  };

  static void _ListUsersScreen() { ListUsersScreen::ShowUserListScreen(); }
  static void _AddNewUserScreen() { AddNewUserScreen::ShowAddNewUserScreen(); }
  static void _DeleteUserScreen() { DeleteUserScreen::ShowDeleteUserScreen(); }
  static void _UpdateUserScreen() { UpdateUserScreen::ShowUpdateUserScreen(); }
  static void _FindUserScreen() { FindUser::showFindUserScreen(); }

  static bool _performManageUsersOption(enChoice selectedChoice) {
    switch (selectedChoice) {
    case eListUsers:
      _ListUsersScreen();
      break;
    case eAddNewUser:
      _AddNewUserScreen();
      break;
    case eDeleteUser:
      _DeleteUserScreen();
      break;
    case eUpdateUser:
      _UpdateUserScreen();
      break;
    case eFindUser:
      _FindUserScreen();
      break;
    case eMainMenu:
      return false;
    }
    return true;
  }

public:
  static void showManageUsersScreen() {
    bool isContinue = true;
    while (isContinue) {
      system("clear");
      _drawScreenHeader("Manage Users");
      enChoice selectedChoice =
          (enChoice)_choice({"List Users", "Add New User", "Delete User",
                             "Update User", "Find User", "Main Menu"});

      isContinue = _performManageUsersOption(selectedChoice);
    }
  }
};
