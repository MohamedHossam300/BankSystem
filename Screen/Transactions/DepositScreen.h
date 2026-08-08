#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <cctype>
#include <cfloat>
#include <climits>
#include <cstdlib>
#include <iostream>

using namespace std;

class DepositScreen : protected Screen {
public:
  static void ShowDepositeScreen() {
    system("clear");
    Screen::_drawScreenHeader("Deposit Screen");

    string accountNumber;
    bool flag = true;
    do {
      if (!flag) {
        cout << "This Account number is not Exists\n";
        flag = false;
      }

      cout << "Enter Account Numer: ";
      accountNumber = InputValidate::ReadString();
      flag = Client::isClientExists(accountNumber);
    } while (!flag);

    Client client = Client::Find(accountNumber);

    client.Print();
    cout << endl;
    cout << "Please enter deposit Number? ";
    double amount = InputValidate::ReadNumberBetween<double>(0, DBL_MAX);

    cout << "Are you sure that you want to continue this transaction?";
    char c;
    cin >> c;
    if (tolower(c) == 'y') {
      switch (client.Deposit(amount)) {
      case Client::enSaveState::eSuccess:
        cout << amount << " has been deposited successfully to your Account \n";
        break;
      case Client::enSaveState::eEmptyError:
        cout << "You Can't Deposit an amount to an Empty Client\n";
        break;
      default:
        break;
      }
    } else {
      cout << "This operation has been canceled\n";
    }

    Screen::_suspendScreen();
  }
};
