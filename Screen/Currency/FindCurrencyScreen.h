#pragma once

#include "../../Core/Currency.h"
#include "../Screen.h"
#include <iostream>

using namespace std;

class FindCurrencyScreen : protected Screen {
private:
  static void _print(Currency currency) {
    cout << '\n';
    cout << "Country : " << currency.Country() << '\n';
    cout << "Code    : " << currency.CurrencyCode() << '\n';
    cout << "Name    : " << currency.CurrencyName() << '\n';
    cout << "Rate(1$): " << currency.Rate() << '\n';
  }

public:
  static void showFindCurrencyScreen() {
    system("clear");
    Screen::_drawScreenHeader("Find Currency Screen");
    enum enSearchBy { Code = 1, Country = 2 };

    cout << "Find By: [1] Code or [2] Country? ";
    int searchBy = InputValidate::ReadNumberBetween<int>(1, 2);

    switch (searchBy) {
    case enSearchBy::Code: {
      cout << "Please Enter Currency Code: ";
      string CurrencyCode = InputValidate::ReadString();

      Currency currency = Currency::FindByCode(CurrencyCode);
      if (currency.IsEmpty())
        cout << "Currency Not Found\n";
      else {
        _print(currency);
      }
      break;
    }
    case enSearchBy::Country: {
      cout << "Please Enter Country Name: ";
      string CountryName = InputValidate::ReadString();

      Currency currency = Currency::FindByCountry(CountryName);
      if (currency.IsEmpty())
        cout << "Currency Not Found\n";
      else {
        _print(currency);
      }

      break;
    }
    }

    Screen::_suspendScreen();
  }
};
