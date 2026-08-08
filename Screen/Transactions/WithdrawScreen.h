#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <cctype>
#include <cfloat>
#include <climits>
#include <cstdlib>
#include <iostream>

using namespace std;

class WithdrawScreen : protected Screen {
public:
  static void ShowWithdrawScreen() {
    system("clear");
    Screen::_drawScreenHeader("Withdraw Screen");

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
    cout << "Please enter Withdraw Number? ";
    double amount = InputValidate::ReadNumberBetween<double>(0, DBL_MAX);

    cout << "Are you sure that you want to continue this transaction?";
    char c;
    cin >> c;
    if (tolower(c) == 'y') {
      switch (client.Withdraw(amount)) {
      case Client::enSaveState::eSuccess:
        cout << amount
             << " has been Withdrawed successfully to your Account \n";
        break;
      case Client::enSaveState::eEmptyError:
        cout << "You Can't Withdraw an amount to an Empty Client\n";
        break;
      case Client::enSaveState::eInvalidAmountNumber:
        cout << "You Can't Withdraw an amount more than your balance\n";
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
