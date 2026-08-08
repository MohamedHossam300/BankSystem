#pragma once

#include "../Screen.h"
#include "DepositScreen.h"
#include "TotalBalancesScreen.h"
#include "TransferLogScreen.h"
#include "TransferScreen.h"
#include "WithdrawScreen.h"
#include <iostream>

using namespace std;

class TransactionsScreen : protected Screen {
private:
  enum enChoice {
    eDeposit = 1,
    eWithdraw = 2,
    eTotalBalances = 3,
    eTransfer = 4,
    eTransferLog = 5,
    eMainMenu = 6
  };

  static void _DepositScreen() { DepositScreen::ShowDepositeScreen(); }

  static void _Withdraw() { WithdrawScreen::ShowWithdrawScreen(); }

  static void _TotalBalances() {
    TotalBalancesScreen::ShowTotalBalancesScreen();
  }

  static void _Transfer() { TransferScreen::ShowTransferScreen(); }
  static void _TransferLog() { TransferLogScreen::ShowLoginRegisterScreen(); }

  static bool _performTransactionsOption(enChoice selectedChoice) {
    switch (selectedChoice) {
    case eDeposit:
      _DepositScreen();
      break;
    case eWithdraw:
      _Withdraw();
      break;
    case eTotalBalances:
      _TotalBalances();
      break;
    case eTransfer:
      _Transfer();
      break;
    case eTransferLog:
      _TransferLog();
      break;
    case eMainMenu:
      return false;
    }
    return true;
  }

public:
  static void showTransactionsScreen() {
    bool isContinue = true;
    while (isContinue) {
      system("clear");
      _drawScreenHeader("Transactions");
      enChoice selectedChoice =
          (enChoice)_choice({"Deposit", "Withdraw", "Total Balances",
                             "Transfer", "Transfer Log", "Main Menu"});

      isContinue = _performTransactionsOption(selectedChoice);
    }
  }
};
