#pragma once

#include "../../Core/User.h"
#include "../Screen.h"
#include "FindUser.h"
#include <cctype>
#include <iostream>

using namespace std;

class AddNewUserScreen : protected Screen {
private:
  static void _setPermissions(User &user) {

    cout << "Do want to give full access?";
    char c;
    cin >> c;
    if (tolower(c) == 'y')
      user.setPermissions(-1);
    else {
      int permissions = 0b00000000;
      cout << "Do you want to give access to: \n";
      char c;
      cout << "Show Client List?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eListClients;

      cout << "Add new Client?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eAddNewClient;

      cout << "Delete Client?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eDeleteClient;

      cout << "Update Client?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eUpdateClient;

      cout << "Find Client?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eFindClient;

      cout << "Transactions?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eTransactions;

      cout << "Manage Users?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eManageUsers;

      cout << "Show All Login Registers?";
      cin >> c;
      if (tolower(c) == 'y')
        permissions |= User::enPermissions::eLoginRegister;

      user.setPermissions(permissions);
    }
  }

  static void _ReadUserInfo(User &user) {

    cout << "Enter First Name: ";
    string firstName = InputValidate::ReadString();
    user.setFirstName(firstName);

    cout << "Enter Last Name: ";
    string lastName = InputValidate::ReadString();
    user.setLastName(lastName);

    cout << "Enter Phone Number: ";
    string Phone = InputValidate::ReadString();
    user.setPhone(Phone);

    cout << "Enter Email: ";
    string email = InputValidate::ReadString();
    user.setEmail(email);

    cout << "Enter Pin Code: ";
    string Password = InputValidate::ReadString();
    user.setPassword(Password);

    _setPermissions(user);
  }

public:
  static void ShowAddNewUserScreen() {
    system("clear");
    Screen::_drawScreenHeader("Add New User");

    string UserName;
    bool flag = false;
    do {
      if (flag) {
        cout << "This Account number is Exists\n";
        flag = false;
      }

      cout << "Enter Account Numer: ";
      UserName = InputValidate::ReadString();
      flag = User::isUserExists(UserName);

    } while (flag);

    User newUser = User::createNewUser(UserName);
    _ReadUserInfo(newUser);

    User::enSaveState saveState = newUser.save();

    if (saveState == User::enSaveState::eAccountAlreadyExists) {
      cout << "You can add this account as this account Number is already "
              "Exists\n";
    } else if (saveState == User::enSaveState::eSuccess) {
      cout << "This Client is Added Successfully\n";
      FindUser::PrintUser(newUser);
    } else if (saveState == User::enSaveState::eEmptyError) {
      cout << "You can't add an Empty account";
    }

    Screen::_suspendScreen();
  }
};
