#pragma once

#include "../Lib/stringLib.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Currency {
private:
  inline static const string FileDirectory = "./Data/Currencies.txt";
  inline static const string separator = "#//#";

  enum enMode { EmptyMode = 0, UpdateMode = 1 };
  enMode _Mode;
  string _Country, _CurrencyCode, _CurrencyName;
  float _Rate;

  static string _convertCurrencyObjToLinearString(Currency currency) {
    return currency._Country + separator + currency._CurrencyCode + separator +
           currency._CurrencyName + separator + to_string(currency.Rate());
  }

  static Currency _convertLinearStringToCurrencyObj(string currency) {
    vector<string> vWords = stringLib::split(currency, separator);

    return Currency(vWords[0], vWords[1], vWords[2], stof(vWords[3]));
  }

  static Currency _createEmptyCurrencyObj() {
    return Currency("", "", "", 0, enMode::EmptyMode);
  }

  void _update() {
    vector<Currency> currencies = GetCurrenciesList();
    fstream myFile;
    myFile.open(FileDirectory, ios::out);
    if (myFile.is_open()) {
      for (Currency &c : currencies) {
        if (c.CurrencyCode() == this->CurrencyCode()) {
          c.setRate(_Rate);
        }

        myFile << _convertCurrencyObjToLinearString(c) << '\n';
      }

      myFile.close();
    }
  }

  static double _convertToUSD(string CurrencyCode, double amount) {
    double CurrencyRate = Currency::FindByCode(CurrencyCode).Rate();

    return amount / CurrencyRate;
  }

  static double _convertfromUSD(string CurrencyCode, double amount) {
    double CurrencyRate = Currency::FindByCode(CurrencyCode).Rate();

    return amount * CurrencyRate;
  }

public:
  Currency(string Country, string CurrencyCode, string CurrencyName, float Rate,
           enMode Mode = enMode::UpdateMode) {
    _Country = Country;
    _CurrencyCode = CurrencyCode;
    _CurrencyName = CurrencyName;
    _Rate = Rate;
    _Mode = Mode;
  }

  string Country() { return _Country; }

  string CurrencyCode() { return _CurrencyCode; }

  string CurrencyName() { return _CurrencyName; }

  float Rate() { return _Rate; }
  void setRate(float Rate) { _Rate = Rate; }

  bool IsEmpty() { return _Mode == enMode::EmptyMode; }

  enum enUpdateState { eSuccess, empty, NoChangeHasHappened };

  enUpdateState UpdateRate(float NewRate) {
    if (NewRate == _Rate)
      return enUpdateState::NoChangeHasHappened;

    if (IsEmpty())
      return enUpdateState::empty;

    _Rate = NewRate;
    _update();
    return eSuccess;
  }

  static Currency FindByCode(string CurrencyCode) {
    fstream myFile;
    myFile.open(FileDirectory, ios::in);
    Currency currency = _createEmptyCurrencyObj();

    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        Currency Searched_Currency = _convertLinearStringToCurrencyObj(record);
        if (Searched_Currency._CurrencyCode == CurrencyCode) {
          currency = Searched_Currency;
          break;
        }
      }

      myFile.close();
    }

    return currency;
  }

  static Currency FindByCountry(string Country) {
    fstream myFile;
    myFile.open(FileDirectory, ios::in);
    Currency currency = _createEmptyCurrencyObj();

    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        Currency Searched_Currency = _convertLinearStringToCurrencyObj(record);
        if (Searched_Currency._Country == Country) {
          currency = Searched_Currency;
          break;
        }
      }

      myFile.close();
    }

    return currency;
  }

  static bool IsCurrencyExists(string CurrencyCode) {
    fstream myFile;
    myFile.open(FileDirectory, ios::in);

    bool flag = false;
    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        Currency Searched_Currency = _convertLinearStringToCurrencyObj(record);
        if (Searched_Currency._CurrencyCode == CurrencyCode) {
          flag = true;
          break;
        }
      }

      myFile.close();
    }

    return flag;
  }

  static vector<Currency> GetCurrenciesList() {
    vector<Currency> vCurrencies;
    {
      fstream myFile;
      myFile.open(FileDirectory, ios::in);

      if (myFile.is_open()) {
        string record;
        while (getline(myFile, record)) {
          vCurrencies.push_back(_convertLinearStringToCurrencyObj(record));
        }
      }

      myFile.close();
    }

    return vCurrencies;
  }

  static double covertBetweenCurrencies(string CodeFrom, string CodeTo,
                                        double amount) {
    return _convertfromUSD(CodeTo, _convertToUSD(CodeFrom, amount));
  }
};
