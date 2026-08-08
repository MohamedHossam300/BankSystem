#pragma once

#include "../../Core/Client.h"
#include "../Screen.h"
#include <iostream>

using namespace std;

class AddNewClientScreen : protected Screen {
private:
  static void _ReadClientInfo(Client &client) {
    cout << "Enter First Name: ";
    string firstName = InputValidate::ReadString();
    client.setFirstName(firstName);

    cout << "Enter Last Name: ";
    string lastName = InputValidate::ReadString();
    client.setLastName(lastName);

    cout << "Enter Phoen Number: ";
    string Phone = InputValidate::ReadString();
    client.setPhone(Phone);

    cout << "Enter Email: ";
    string email = InputValidate::ReadString();
    client.setEmail(email);

    cout << "Enter Pin Code: ";
    string pinCode = InputValidate::ReadString();
    client.setPinCode(pinCode);

    cout << "Enter Balance: ";
    double Balance = InputValidate::ReadNumber<double>();
    client.setAccountBalance(Balance);
  }

public:
  static void ShowAddNewClientScreen() {
    system("clear");
    Screen::_drawScreenHeader("Add New Client");

    string accountNumber;
    bool flag = false;
    do {
      if (flag) {
        cout << "This Account number is Exists\n";
        flag = false;
      }

      cout << "Enter Account Numer: ";
      accountNumber = InputValidate::ReadString();
      flag = Client::isClientExists(accountNumber);

    } while (flag);

    Client newClient = Client::createNewClient(accountNumber);
    _ReadClientInfo(newClient);

    Client::enSaveState saveState = newClient.save();

    if (saveState == Client::enSaveState::eAccountAlreadyExists) {
      cout << "You can add this account as this account Number is already "
              "Exists\n";
    } else if (saveState == Client::enSaveState::eSuccess) {
      cout << "This Client is Added Successfully\n";
      newClient.Print();
    } else if (saveState == Client::enSaveState::eEmptyError) {
      cout << "You can't add an Empty account";
    }

    Screen::_suspendScreen();
  }
};
