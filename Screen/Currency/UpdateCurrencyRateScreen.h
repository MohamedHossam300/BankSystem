#pragma once

#include "../../Core/Currency.h"
#include "../Screen.h"
#include <cctype>
#include <cfloat>
#include <iostream>

using namespace std;

class UpdateCurrencyRateScreen : protected Screen {
private:
  static void _print(Currency currency) {
    cout << '\n';
    cout << "Country : " << currency.Country() << '\n';
    cout << "Code    : " << currency.CurrencyCode() << '\n';
    cout << "Name    : " << currency.CurrencyName() << '\n';
    cout << "Rate(1$): " << currency.Rate() << '\n';
  }

public:
  static void showUpdateCurrencyRateScreen() {
    system("clear");
    Screen::_drawScreenHeader("Update Currency Rate");

    cout << "Please Enter Currency Code: ";
    string code = InputValidate::ReadString();

    Currency currency = Currency::FindByCode(code);

    if (currency.IsEmpty())
      cout << "This currency not Exists";
    else {
      _print(currency);
      cout << "are you sure that you want to update the rate of this Currency? "
              "y/n";
      char c;
      cin >> c;

      if (tolower(c) == 'y') {
        cout << "Enter New Rate: ";
        double newRate = InputValidate::ReadNumberBetween<double>(0, DBL_MAX);

        switch (currency.UpdateRate(newRate)) {
        case Currency::empty:
          cout << "You can't Update an Empty Currency\n";
          break;
        case Currency::NoChangeHasHappened:
          cout << "The new Rate is equal to the older one\n";
          break;
        case Currency::eSuccess:
          cout << "The Currency Rate has been updated Successfuly\n";
          break;
        }
      } else {
        cout << "Currency Rate Updating proccess has been canceled\n";
      }
    }

    Screen::_suspendScreen();
  }
};
