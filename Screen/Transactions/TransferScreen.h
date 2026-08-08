#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <cctype>
#include <cfloat>
#include <climits>
#include <cstdlib>
#include <iostream>

using namespace std;

class TransferScreen : protected Screen {
public:
  static void ShowTransferScreen() {
    system("clear");
    Screen::_drawScreenHeader("Transfer Screen");

    string fromAccountNumber;
    bool flag = true;
    do {
      if (!flag)
        cout << "This Account number is not Exists\n";

      cout << "Enter Account Numer: ";
      fromAccountNumber = InputValidate::ReadString();
      flag = Client::isClientExists(fromAccountNumber);
    } while (!flag);

    Client fromClient = Client::Find(fromAccountNumber);

    fromClient.Print();

    string toAccountNumber;
    flag = true;
    do {
      if (!flag) {
        cout << "This Account number is not Exists\n";
        flag = false;
      }

      cout << "Enter Account Numer: ";
      toAccountNumber = InputValidate::ReadString();
      flag = Client::isClientExists(toAccountNumber);
    } while (!flag);

    Client toClient = Client::Find(toAccountNumber);

    toClient.Print();

    cout << endl;
    cout << "Please enter Transfer Amount Number? ";
    double amount = InputValidate::ReadNumberBetween<double>(0, DBL_MAX);

    cout << "Are you sure that you want to continue this transaction?";
    char c;
    cin >> c;
    if (tolower(c) == 'y') {
      switch (fromClient.Transfer(toAccountNumber, amount)) {
      case Client::enSaveState::eSuccess:
        cout << amount << " has been Transfered successfully to \n"
             << toClient.accountNumber();
        break;
      case Client::enSaveState::eEmptyError:
        cout << "You Can't Transfer an amount to an Empty Client\n";
        break;
      case Client::enSaveState::eAccountNotExists:
        cout << "From/To Account Not Exists\n";
        break;
      case Client::enSaveState::eInvalidAmountNumber:
        cout << "This is an invalid amount\n";
        break;
      case Client::enSaveState::eTransferToSameClient:
        cout << "You can't Transfer To Your Account! You can do Deposit "
                "Transaction instead\n";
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
