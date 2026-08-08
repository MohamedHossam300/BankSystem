#pragma once

#include "../../Core/Currency.h"
#include "../Screen.h"
#include <cfloat>
#include <iostream>

using namespace std;

class CurrencyCalculatorScreen : protected Screen {
public:
  static void showCurrencyCalculatorScreen() {
    bool is_continue = true;
    while (is_continue) {
      system("clear");
      Screen::_drawScreenHeader("Currency Calculator");

      cout << "Please Enter Currency1 code: ";
      string Currency1Code = InputValidate::ReadString();

      cout << "Please Enter Currency1 code: ";
      string Currency2Code = InputValidate::ReadString();

      cout << "Enter the amount that you want to exchange?";
      double amount = InputValidate::ReadNumberBetween<double>(0, DBL_MAX);

      cout << amount << ' ' << Currency1Code << " = "
           << Currency::covertBetweenCurrencies(Currency1Code, Currency2Code,
                                                amount)
           << " " << Currency2Code << '\n';
      ;

      cout << "Do you want to perform another calculation? y/n";
      char c;
      cin >> c;

      if (tolower(c) != 'y')
        is_continue = false;
    }
  }
};
