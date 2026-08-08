#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

class ClientListScreen : protected Screen {
private:
  static void _printClientRecord(Client client) {
    cout << " " << setw(15) << client.accountNumber() << " | " << setw(21)
         << client.fullName() << " | " << setw(12) << client.phone() << " | "
         << setw(18) << client.email() << " | " << setw(10) << client.pinCode()
         << " | " << setw(8) << client.accountBalance() << '\n';
  }

public:
  static void ShowClientListScreen() {
    vector<Client> vClients = Client::getClientsList();
    system("clear");

    Screen::_drawScreenHeader("Show All Clients List",
                              "(" + to_string(vClients.size()) + ") Client" +
                                  ((vClients.size() > 1) ? "s" : ""));

    cout << "__________________________________________________________________"
            "__________________________________\n";
    cout << "| Account Number | Client Name           | Phone        | Email   "
            "    "
            "       | Pin Code   | Balance     \n";
    cout << "__________________________________________________________________"
            "__________________________________\n";

    for (Client &c : vClients) {
      _printClientRecord(c);
    }
    Screen::_suspendScreen();
  }
};
