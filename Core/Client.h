#pragma once

#include "../Global.h"
#include "../Lib/Date.h"
#include "../Lib/TimeLib.h"
#include "../Lib/stringLib.h"
#include "Person.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Client : public Person {
public:
  struct stTransferLog {
    string DateAndTime, fromAccountNumber, toAccountNumber;
    double prevBalance, currentBalance, TrnasferedAmount;
    string User;
  };

private:
  inline static const string fileDirectory = "./Data/Clients.txt";
  inline static const string _TransferLogDirectory = "./Data/TransferLog.txt";
  inline static const string separator = "#//#";

  string _accountNumber, _pinCode;
  double _accountBalance;
  enum enState { eEmpty, eUpdate, eAddNew, eDelete };
  enState _state;

  static Client _stringVectorToClient(vector<string> vWords) {
    return Client(vWords[0], vWords[1], vWords[2], vWords[3], vWords[4],
                  vWords[5], stod(vWords[6]));
  }

  static Client _convertLinearStringToClient(string s, string separator) {
    return _stringVectorToClient(stringLib::split(s, separator));
  };

  static string _convertClientToLinearString(Client &client, string separator) {
    return client.firstName() + separator + client.lastName() + separator +
           client.email() + separator + client.phone() + separator +
           client.accountNumber() + separator + client.pinCode() + separator +
           to_string(client.accountBalance());
  }

  static vector<string> _convertClientVectorToString(vector<Client> &vClients,
                                                     string separator) {
    vector<string> vRecords;
    for (Client &c : vClients)
      if (!c.isMarkedToDelete())
        vRecords.push_back(_convertClientToLinearString(c, separator));

    return vRecords;
  }

  static Client _createEmptyClientObject() {
    return Client("", "", "", "", "", "", 0, enState::eEmpty);
  }

  bool _isEmpty() { return (_state == enState::eEmpty); }

  static vector<Client> _loadRecordsFromFile(string fileName) {
    vector<Client> vRecords;
    fstream myFile;
    myFile.open(fileName, ios::in);
    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        if (record != "")
          vRecords.push_back(_convertLinearStringToClient(record, separator));
      }
      myFile.close();
    }

    return vRecords;
  }

  static void _overwriteRecordsFromVector(vector<string> Records, string dir) {
    fstream myFile;
    myFile.open(dir, ios::out);
    if (myFile.is_open()) {
      for (string &s : Records) {
        myFile << s << '\n';
      }

      myFile.close();
    }
  }

  static void _appendRecordToFile(string Record, string dir) {
    fstream myFile;
    myFile.open(dir, ios::out | ios::app);
    if (myFile.is_open()) {
      if (Record != "")
        myFile << Record << '\n';

      myFile.close();
    }
  }

  void _update() {
    vector<Client> vClients = _loadRecordsFromFile(fileDirectory);

    for (Client &c : vClients) {
      if (c.accountNumber() == _accountNumber) {
        c = *this;
        break;
      }
    }

    _overwriteRecordsFromVector(
        _convertClientVectorToString(vClients, separator), fileDirectory);
  }

  void _addNew() {
    _appendRecordToFile(_convertClientToLinearString(*this, separator),
                        fileDirectory);
  }

  void _markForDelete() { _state = enState::eDelete; }

  static stTransferLog _stringVectorToRecord(vector<string> vWords) {
    return {vWords[0],       vWords[1],       vWords[2], stod(vWords[3]),
            stod(vWords[4]), stod(vWords[5]), vWords[6]};
  }

  static stTransferLog _convertLinearStringToTransferLog(string s,
                                                         string separator) {
    return _stringVectorToRecord(stringLib::split(s, separator));
  }

  void _saveTransferLog(Client toClient, double amount) {
    Date currentDate;
    TimeLib currentTime;

    fstream myFile;
    myFile.open(_TransferLogDirectory, ios::out | ios::app);

    if (myFile.is_open()) {
      myFile << currentDate.toString() << " - " << currentTime.toString()
             << separator << _accountNumber << separator
             << toClient.accountNumber() << separator
             << accountBalance() + amount << separator << accountBalance()
             << separator << amount << separator << CurrentUser.UserName()
             << '\n';

      myFile.close();
    }
  }

public:
  Client(string firstName, string lastName, string email, string phone,
         string accountNumber, string pinCode, double accountBalance,
         enState state = enState::eUpdate)
      : Person(firstName, lastName, email, phone) {
    _accountNumber = accountNumber;
    _pinCode = pinCode;
    _accountBalance = accountBalance;
    _state = state;
  }
  string accountNumber() { return _accountNumber; }

  string pinCode() { return _pinCode; }
  void setPinCode(string pinCode) { _pinCode = pinCode; }

  double accountBalance() { return _accountBalance; }
  void setAccountBalance(double accountBalance) {
    _accountBalance = accountBalance;
    if (accountBalance < 0)
      _accountBalance = 0;
  }

  void Print() {

    cout << "First Name  : " << firstName() << '\n';
    cout << "Last Name   : " << lastName() << '\n';
    cout << "Full Name   : " << fullName() << '\n';
    cout << "Email       : " << email() << '\n';
    cout << "Phone       : " << phone() << '\n';
    cout << "Acc. Number : " << _accountNumber << '\n';
    cout << "pin Code    : " << _pinCode << '\n';
    cout << "Balance     : " << _accountBalance << '\n';
  }

  static Client Find(string accountNumber) {
    string s;
    fstream myFile;
    myFile.open(fileDirectory, ios::in);
    if (myFile.is_open()) {
      while (getline(myFile, s)) {

        Client searshed_client = _convertLinearStringToClient(s, separator);
        if (searshed_client._accountNumber == accountNumber)
          return searshed_client;
      }

      myFile.close();
    }

    return _createEmptyClientObject();
  }

  static Client Find(string accountNumber, string pinCode) {
    string s;
    fstream myFile;
    myFile.open(fileDirectory, ios::in);
    if (myFile.is_open()) {
      while (getline(myFile, s)) {
        Client searshed_client = _convertLinearStringToClient(s, separator);
        if ((searshed_client._accountNumber == accountNumber) &&
            (searshed_client._pinCode == pinCode))
          return searshed_client;
      }

      myFile.close();
    }

    return _createEmptyClientObject();
  }

  static bool isClientExists(string accountNumber) {
    string s;
    fstream myFile;
    myFile.open(fileDirectory, ios::in);
    if (myFile.is_open()) {
      while (getline(myFile, s)) {
        Client searshed_client = _convertLinearStringToClient(s, separator);
        if ((searshed_client._accountNumber == accountNumber))
          return true;
      }

      myFile.close();
    }

    return false;
  }

  bool isMarkedToDelete() { return _state == enState::eDelete; }

  enum enSaveState {
    eEmptyError,
    eSuccess,
    eAccountAlreadyExists,
    eAccountNotExists,
    eInvalidAmountNumber,
    eTransferToSameClient
  };

  enSaveState save() {
    switch (_state) {
    case enState::eEmpty:
      return enSaveState::eEmptyError;
    case enState::eUpdate:
      _update();
      return enSaveState::eSuccess;
    case enState::eAddNew:
      if (isClientExists(_accountNumber))
        return enSaveState::eAccountAlreadyExists;
      else {
        _addNew();
        _state = enState::eUpdate;
        return enSaveState::eSuccess;
      }
    default:
      return enSaveState::eAccountNotExists;
    }
  }

  static Client createNewClient(string firstName, string lastName, string email,
                                string phone, string accountNumber,
                                string pinCode, double accountBalance) {
    return Client(firstName, lastName, email, phone, accountNumber, pinCode,
                  accountBalance, enState::eAddNew);
  }

  static Client createNewClient(string accountNumber) {
    return Client("", "", "", "", accountNumber, "", 0, enState::eAddNew);
  }

  enSaveState Delete() {
    vector<Client> vClients = _loadRecordsFromFile(fileDirectory);

    for (Client &c : vClients) {
      if (c.accountNumber() == _accountNumber) {
        c._markForDelete();
        _markForDelete();
        break;
      }
    }

    if (!isMarkedToDelete())
      return enSaveState::eAccountNotExists;

    _overwriteRecordsFromVector(
        _convertClientVectorToString(vClients, separator), fileDirectory);

    *this = _createEmptyClientObject();

    return enSaveState::eSuccess;
  }

  static vector<Client> getClientsList() {
    return _loadRecordsFromFile(fileDirectory);
  }

  enSaveState Deposit(double amount) {
    setAccountBalance(amount + accountBalance());
    return save();
  }

  enSaveState Withdraw(double amount) {
    if (amount > accountBalance())
      return eInvalidAmountNumber;
    else {
      setAccountBalance(accountBalance() - amount);
      return save();
    }
  }

  enSaveState Transfer(string accountNumber, double amount) {
    Client toClient = Client::Find(accountNumber);
    if (_accountNumber == accountNumber)
      return eTransferToSameClient;
    else if (!toClient._isEmpty() && !_isEmpty()) {
      if (amount > accountBalance())
        return eInvalidAmountNumber;
      else {
        setAccountBalance(accountBalance() - amount);
        toClient.Deposit(amount);
        _saveTransferLog(toClient, amount);
        return save();
      }
    } else {
      return eAccountNotExists;
    }
  }
  static vector<stTransferLog> getAllTransferLogRecords() {
    vector<stTransferLog> vRecords;
    fstream myFile;
    myFile.open(_TransferLogDirectory, ios::in);

    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        vRecords.push_back(
            _convertLinearStringToTransferLog(record, separator));
      }
      myFile.close();
    }

    return vRecords;
  }
};
