#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <iostream>

using namespace std;

class TransferLogScreen : protected Screen {
private:
  static void _printTransferLogRecord(Client::stTransferLog &record) {
    cout << " " << setw(19) << record.DateAndTime << " | " << setw(4)
         << record.fromAccountNumber << " | " << setw(4)
         << record.toAccountNumber << " | " << setw(10) << record.prevBalance
         << " | " << setw(7) << record.currentBalance << " | " << record.User
         << '\n';
  }

public:
  static void ShowLoginRegisterScreen() {
    vector<Client::stTransferLog> vRecords = Client::getAllTransferLogRecords();
    system("clear");

    Screen::_drawScreenHeader("Show Transfer Log List",
                              "(" + to_string(vRecords.size()) + ") Record" +
                                  ((vRecords.size() > 1) ? "s" : ""));

    cout << "__________________________________________________________________"
            "______\n";
    cout << "| Date / Time        | form | To   | p. Balance | Balance | User  "
            "      \n";
    cout << "__________________________________________________________________"
            "______\n";

    for (Client::stTransferLog &record : vRecords) {
      _printTransferLogRecord(record);
    }
    cout << "__________________________________________________________________"
            "______\n";
    Screen::_suspendScreen();
  }
};
