#pragma once

#include "../Core/User.h"
#include "../Global.h"
#include "../Screen/Client/ClientListScreen.h"
#include "./Client/AddNewClientScreen.h"
#include "./Client/DeleteClient.h"
#include "./Client/FindScreen.h"
#include "./Client/UpdateClient.h"
#include "./Currency/CurrencyExchangeScreen.h"
#include "./Transactions/TransactionScreen.h"
#include "./User/FindUser.h"
#include "./User/ManageUsersScreen.h"
#include "LoginRegisterScreen.h"
#include "Screen.h"
#include <cstdlib>
#include <iostream>

using namespace std;

class MainScreen : protected Screen {
private:
  enum enChoice {
    eShowList = 1,
    eAdd = 2,
    eDelete = 3,
    eUpdate = 4,
    eFind = 5,
    eTransactions = 6,
    eManageUsers = 7,
    eLoginRegister = 8,
    eCurrencyExchange = 9,
    eExit = 10
  };

  static void _ShowClientListScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eListClients))
      return;

    ClientListScreen::ShowClientListScreen();
  }

  static void _AddNewClientScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eAddNewClient))
      return;

    AddNewClientScreen::ShowAddNewClientScreen();
  }

  static void _DeleteClientScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eDeleteClient))
      return;

    DeleteClient::ShowDeleteClientScreen();
  }

  static void _UpdateClientInfoScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eUpdateClient))
      return;

    UpdateClientScreen::ShowAddNewClientScreen();
  }

  static void _FindClientScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eFindClient))
      return;

    FindScreen::ShowFindClientScreen();
  }

  static void _TransactionsScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eTransactions))
      return;

    TransactionsScreen::showTransactionsScreen();
  }

  static void _ManageUsersScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eManageUsers))
      return;

    ManageUsesrsScreen::showManageUsersScreen();
  }

  static void _ShowLoginRegisterScreen() {
    if (!Screen::_CheckAccessRights(User::enPermissions::eLoginRegister))
      return;

    LoginRegisterScreen::ShowLoginRegisterScreen();
  }

  static void _showCurrencyExchangeScreen() {
    CurrencyExchangeScreen::showCurrencyExchangeScreen();
  }

  static bool _performMainMenuOption(enChoice selectedChoice) {
    switch (selectedChoice) {
    case eShowList:
      _ShowClientListScreen();
      break;
    case eAdd:
      _AddNewClientScreen();
      break;
    case eDelete:
      _DeleteClientScreen();
      break;
    case eUpdate:
      _UpdateClientInfoScreen();
      break;
    case eFind:
      _FindClientScreen();
      break;
    case eTransactions:
      _TransactionsScreen();
      break;
    case eManageUsers:
      _ManageUsersScreen();
      break;
    case eLoginRegister:
      _ShowLoginRegisterScreen();
      break;
    case eCurrencyExchange:
      _showCurrencyExchangeScreen();
      break;
    case eExit:
      CurrentUser.ClearObject();
      return false;
    }

    return true;
  }

public:
  static void showMainMenuScreen() {
    bool isContinue = true;
    while (isContinue) {
      system("clear");
      _drawScreenHeader("Main Screen");
      enChoice selectedChoice = (enChoice)_choice(
          {"Show Client List", "Add New Client", "Delete Client",
           "Update Client Info", "Find Client", "Transactions", "Manage Users",
           "Show All Login Registers", "Currency Exchange", "Logout"});

      isContinue = _performMainMenuOption(selectedChoice);
    }
  }
};
