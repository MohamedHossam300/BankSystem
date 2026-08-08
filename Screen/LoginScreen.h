#pragma once

#include "../Core/User.h"
#include "../Global.h"
#include "../Lib/Date.h"
#include "../Lib/TimeLib.h"
#include "../Screen/MainScreen.h"
#include "Screen.h"
#include <fstream>
#include <iostream>

using namespace std;

class LoginScreen : protected Screen {
private:
  inline static short _tries = 3;

  static void _performMainMenu() {
    bool LoginFaild = false;
    do {
      cout << "Enter Your User Name: ";
      string UserName = InputValidate::ReadString();

      cout << "Enter Your Password: ";
      string Password = InputValidate::ReadString();

      CurrentUser = User::Find(UserName, Password);
      LoginFaild = CurrentUser.isEmpty();
      if (LoginFaild) {
        _tries--;
        cout << "Invalid User Name Or Password\n";
        cout << "You have " << _tries << "Tries\n";
        if (!_tries) {
          cout << "The system has been locked after 3 Failed Tries\n";
          return;
        }
      }
    } while (LoginFaild);

    _tries = 3;
    CurrentUser.RegisterLogin();
    MainScreen::showMainMenuScreen();
  }

public:
  static void ShowLoginScreen() {
    while (_tries) {
      system("clear");
      Screen::_drawScreenHeader("Login Screen");
      _performMainMenu();
    }
  }
};
