#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <iomanip>
#include <ios>
#include <iostream>
#include <string>

using namespace std;

class TotalBalancesScreen : protected Screen {
private:
  inline static double _TotalBalances = 0;
  static void _printClientRecord(Client client) {
    cout << " " << setw(15) << client.accountNumber() << " | " << setw(21)
         << client.fullName() << " | " << setw(8) << client.accountBalance()
         << '\n';

    _TotalBalances += client.accountBalance();
  }

public:
  static void ShowTotalBalancesScreen() {
    _TotalBalances = 0;
    vector<Client> vClients = Client::getClientsList();
    system("clear");

    Screen::_drawScreenHeader("Balances List Screen",
                              "(" + to_string(vClients.size()) + ") Client" +
                                  ((vClients.size() > 1) ? "s" : ""));

    cout << "_______________________________________________________\n";
    cout << "| Account Number | Client Name           | Balance     \n";
    cout << "_______________________________________________________\n";

    for (Client &c : vClients) {
      _printClientRecord(c);
    }
    cout << "_______________________________________________________\n";

    cout << fixed << setprecision(2);
    cout << "Total Balance: " << _TotalBalances;
    Screen::_suspendScreen();
  }
};
