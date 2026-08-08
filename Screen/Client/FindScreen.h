#pragma once

#include "../Screen.h"
#include "./../../Core/Client.h"
#include <cstdlib>
#include <iostream>

using namespace std;

class FindScreen : protected Screen {
public:
  static void ShowFindClientScreen() {

    system("clear");
    Screen::_drawScreenHeader("Find Client");
    bool existsAccountNumber = true;

    string accountNumber;
    do {
      if (!existsAccountNumber) {
        cout << "This Account Number not exists\n";
        existsAccountNumber = true;
      }

      cout << "Enter An Account Number\n";
      accountNumber = InputValidate::ReadString();
      existsAccountNumber = Client::isClientExists(accountNumber);
    } while (!existsAccountNumber);

    Client searshedClient = Client::Find(accountNumber);
    searshedClient.Print();
    Screen::_suspendScreen();
  }
};
