#pragma once

#include "../Lib/Date.h"
#include "../Lib/TimeLib.h"
#include "../Lib/stringLib.h"
#include "Person.h"
#include <climits>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class User : public Person {
public:
  struct stRegisterLoginRecord {
    string DateAndTime, userName, Permissions;
  };

private:
  inline static const string fileDirectory = "./Data/Users.txt";
  inline static const string separator = "#//#";
  inline static const char key = CHAR_MAX;
  inline static const string _RegisterLoginFileDirectory =
      "./Data/LoginLog.txt";

  enum enMode { eEmpty, eUpdate, eAddNew, eDelete };
  enMode _mode;
  string _UserName, _Password;
  int _Permissions;

  static User _stringVectorToUser(vector<string> vWords) {
    return User(vWords[0], vWords[1], vWords[2], vWords[3], vWords[4],
                vWords[5], stoi(vWords[6]));
  }

  static User _convertLinearStringToUser(string s, string separator) {
    return _stringVectorToUser(stringLib::split(s, separator));
  }

  static string _convertUserToLinearString(User &user, string separator) {
    return user.firstName() + separator + user.lastName() + separator +
           user.email() + separator + user.phone() + separator +
           user.UserName() + separator + user.Password() + separator +
           to_string(user.Permissions());
  }

  static vector<string> _convertUserVectorToString(vector<User> &vUsers,
                                                   string separator) {
    vector<string> vRecords;
    for (User &u : vUsers)
      if (!u.isMarkedToDelete())
        vRecords.push_back(_convertUserToLinearString(u, separator));

    return vRecords;
  }

  static vector<User> _loadRecordsFromFile(string fileName) {
    vector<User> vRecords;
    fstream myFile;
    myFile.open(fileName, ios::in);
    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        if (record != "")
          vRecords.push_back(_convertLinearStringToUser(record, separator));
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

  static User _createEmptyUserObject() {
    return User("", "", "", "", "", "", 0, enMode::eEmpty);
  }

  void _addNew() {
    _appendRecordToFile(_convertUserToLinearString(*this, separator),
                        fileDirectory);
  }

  void _markForDelete() { _mode = enMode::eDelete; }

  void _update() {
    vector<User> vUsers = _loadRecordsFromFile(fileDirectory);

    for (User &u : vUsers) {
      if (u.UserName() == _UserName) {
        u = *this;
        break;
      }
    }

    _overwriteRecordsFromVector(_convertUserVectorToString(vUsers, separator),
                                fileDirectory);
  }

  static stRegisterLoginRecord _stringVectorToRecord(vector<string> vWords) {
    return {vWords[0], vWords[1], vWords[2]};
  }

  static stRegisterLoginRecord
  _convertLinearStringToRegisterLogin(string s, string separator) {
    return _stringVectorToRecord(stringLib::split(s, separator));
  }

public:
  enum enPermissions {
    eAll = -1,
    eListClients = 1 << 0,
    eAddNewClient = 1 << 1,
    eDeleteClient = 1 << 2,
    eUpdateClient = 1 << 3,
    eFindClient = 1 << 4,
    eTransactions = 1 << 5,
    eManageUsers = 1 << 6,
    eLoginRegister = 1 << 7
  };

  User(string firstName, string lastName, string email, string phone,
       string UserName, string Password, int Permissions,
       enMode mode = enMode::eUpdate)
      : Person(firstName, lastName, email, phone) {
    _UserName = UserName;
    _Password = Password;
    _Permissions = Permissions;
    _mode = mode;
  }

  string UserName() { return _UserName; }
  void setUserName(string UserName) { _UserName = UserName; }

  string Password() { return _Password; }
  void setPassword(string Password) {
    _Password = stringLib::Encrypt(Password, key);
  }

  int Permissions() { return _Permissions; }
  void setPermissions(int Permissions) { _Permissions = Permissions; }

  static User Find(string UserName) {
    fstream myFile;
    myFile.open(fileDirectory, ios::in);
    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        User searshed_client = _convertLinearStringToUser(record, separator);
        if (searshed_client._UserName == UserName)
          return searshed_client;
      }

      myFile.close();
    }

    return _createEmptyUserObject();
  }

  static User Find(string UserName, string Password) {
    fstream myFile;
    myFile.open(fileDirectory, ios::in);
    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        User searshed_user = _convertLinearStringToUser(record, separator);
        if (searshed_user._UserName == UserName) {
          if (stringLib::Decrypt(searshed_user._Password, key) == Password)
            return searshed_user;
          else
            return _createEmptyUserObject();
        }
      }

      myFile.close();
    }

    return _createEmptyUserObject();
  }

  static bool isUserExists(string UserName) {

    fstream myFile;
    myFile.open(fileDirectory, ios::in);
    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        User searshed_user = _convertLinearStringToUser(record, separator);
        if (searshed_user._UserName == UserName)
          return true;
      }

      myFile.close();
    }

    return false;
  }

  bool isEmpty() {
    if (_mode == enMode::eEmpty) {
      return true;
    } else {
      if (firstName() == "" || lastName() == "" || email() == "" ||
          Password() == "" || UserName() == "")
        return true;
      else
        return false;
    }
  }

  static vector<User> ListUsers() {
    return _loadRecordsFromFile(fileDirectory);
  }

  enum enSaveState {
    eEmptyError,
    eSuccess,
    eAccountAlreadyExists,
    eAccountNotExists,
    eInvalidAmountNumber
  };

  enSaveState save() {
    switch (_mode) {
    case enMode::eEmpty:
      return enSaveState::eEmptyError;
    case enMode::eUpdate:
      if (!isUserExists(UserName()))
        return enSaveState::eAccountNotExists;
      else {
        _update();
        return enSaveState::eSuccess;
      }
    case enMode::eAddNew:
      if (isUserExists(_UserName))
        return enSaveState::eAccountAlreadyExists;
      else if (isEmpty())
        return enSaveState::eEmptyError;
      else {
        _addNew();
        _mode = enMode::eUpdate;
        return enSaveState::eSuccess;
      }
    default:
      return enSaveState::eAccountNotExists;
    }
  }

  bool isMarkedToDelete() { return _mode == enMode::eDelete; }

  enSaveState Delete() {
    vector<User> vUsers = _loadRecordsFromFile(fileDirectory);

    for (User &u : vUsers) {
      if (u.UserName() == _UserName) {
        u._markForDelete();
        _markForDelete();
        break;
      }
    }

    if (!isMarkedToDelete())
      return enSaveState::eAccountNotExists;

    _overwriteRecordsFromVector(_convertUserVectorToString(vUsers, separator),
                                fileDirectory);

    *this = _createEmptyUserObject();

    return enSaveState::eSuccess;
  }

  static User createNewUser(string firstName, string lastName, string email,
                            string phone, string UserName, string Password,
                            int Permissions) {
    return User(firstName, lastName, email, phone, UserName,
                stringLib::Encrypt(Password, key), Permissions,
                enMode::eAddNew);
  }

  static User createNewUser(string UserName) {
    return User("", "", "", "", UserName, "", 0, enMode::eAddNew);
  }

  void ClearObject() { *this = _createEmptyUserObject(); }

  bool CheckPermissions(enPermissions Permission) {
    return ((this->Permissions() & Permission) == Permission);
  }

  void RegisterLogin() {
    Date currentDate;
    TimeLib currentTime;

    fstream myFile;
    myFile.open(_RegisterLoginFileDirectory, ios::out | ios::app);

    if (myFile.is_open()) {
      myFile << currentDate.toString() << " - " << currentTime.toString()
             << separator << UserName() << separator << Permissions() << '\n';

      myFile.close();
    }
  }

  static vector<stRegisterLoginRecord> getAllRegisterLoginRecords() {
    vector<stRegisterLoginRecord> vRecords;
    fstream myFile;
    myFile.open(_RegisterLoginFileDirectory, ios::in);

    if (myFile.is_open()) {
      string record;
      while (getline(myFile, record)) {
        vRecords.push_back(
            _convertLinearStringToRegisterLogin(record, separator));
      }
      myFile.close();
    }

    return vRecords;
  }
};
