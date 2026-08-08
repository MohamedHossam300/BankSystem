#pragma once

#include "../../Core/Currency.h"
#include "../Screen.h"
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

class CurrenciesListScreen : protected Screen {
private:
  static void _printCurrencyRecord(Currency currency) {
    cout << " " << setw(30) << currency.Country() << " | " << setw(6)
         << currency.CurrencyCode() << " | " << setw(39)
         << currency.CurrencyName() << " | " << setw(8) << currency.Rate()
         << '\n';
  }

public:
  static void ShowCurrencyListScreen() {
    vector<Currency> vCurrencies = Currency::GetCurrenciesList();
    system("clear");

    Screen::_drawScreenHeader("Currencies List Screen",
                              "(" + to_string(vCurrencies.size()) +
                                  ") Currenc" +
                                  ((vCurrencies.size() > 1) ? "ies" : "y"));

    cout << "__________________________________________________________________"
            "____________________________\n";
    cout << "| Country                       | code   | Name                   "
            "                 | Rate     \n";
    cout << "__________________________________________________________________"
            "____________________________\n";

    for (Currency &c : vCurrencies)
      _printCurrencyRecord(c);

    cout << "__________________________________________________________________"
            "____________________________\n";

    Screen::_suspendScreen();
  }
};
