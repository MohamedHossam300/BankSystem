#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <cctype>
#include <iostream>

using namespace std;

class DeleteClient : protected Screen {
public:
  static void ShowDeleteClientScreen() {
    system("clear");
    Screen::_drawScreenHeader("Delete Client");

    string accountNumber;
    bool flag = true;
    do {
      if (!flag) {
        cout << "This Account number is not Exists\n";
        flag = true;
      }

      cout << "Enter Account Numer: ";
      accountNumber = InputValidate::ReadString();
      flag = Client::isClientExists(accountNumber);

    } while (!flag);

    Client searshedClient = Client::Find(accountNumber);
    cout << endl;

    searshedClient.Print();

    cout << "Are you sure that you want to Delete This Account(y/n)\n";
    char c;
    cin >> c;
    if (tolower(c) == 'y')
      switch (searshedClient.Delete()) {
      case Client::enSaveState::eSuccess:
        cout << "This account has been deleted successfully\n";
        break;
      case Client::enSaveState::eAccountNotExists:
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
