#pragma once

#include "../Currency/CurrencyCalculatorScreen.h"
#include "../Currency/FindCurrencyScreen.h"
#include "../Currency/UpdateCurrencyRateScreen.h"
#include "../Screen.h"
#include "CurrenciesListScreen.h"
#include <iostream>

using namespace std;

class CurrencyExchangeScreen : protected Screen {
private:
  enum enChoice {
    eListCurrencies = 1,
    eFindCurrency = 2,
    eUpdateRate = 3,
    eCurrencyCalculator = 4,
    eMainMenu = 5
  };

  static void ListCurrencies() {
    CurrenciesListScreen::ShowCurrencyListScreen();
  }
  static void FindCurrency() { FindCurrencyScreen::showFindCurrencyScreen(); }
  static void UpdateRate() {
    UpdateCurrencyRateScreen::showUpdateCurrencyRateScreen();
  }
  static void CurrencyCalculator() {
    CurrencyCalculatorScreen::showCurrencyCalculatorScreen();
  }

  static bool _performCurrencyExchangeOption(enChoice selectedChoice) {
    switch (selectedChoice) {
    case eListCurrencies:
      ListCurrencies();
      break;
    case eFindCurrency:
      FindCurrency();
      break;
    case eUpdateRate:
      UpdateRate();
      break;
    case eCurrencyCalculator:
      CurrencyCalculator();
      break;
    case eMainMenu:
      return false;
    }
    return true;
  }

public:
  static void showCurrencyExchangeScreen() {
    bool isContinue = true;
    while (isContinue) {
      system("clear");
      _drawScreenHeader("Currency Exchange Menu");
      enChoice selectedChoice =
          (enChoice)_choice({"List Currencies", "Find Currency", "Update Rate",
                             "Currency Calculator", "Main Menu"});

      isContinue = _performCurrencyExchangeOption(selectedChoice);
    }
  }
};
