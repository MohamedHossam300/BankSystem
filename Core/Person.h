#pragma once

#include <iostream>

using namespace std;

class Person {
private:
  string _firstName, _lastName, _Email, _phone;

public:
  Person(string firstName, string lastName, string email, string phone) {
    _firstName = firstName, _lastName = lastName, _Email = email,
    _phone = phone;
  }

  string firstName() { return _firstName; }
  void setFirstName(string firstName) { _firstName = firstName; }

  string lastName() { return _lastName; }
  void setLastName(string lastName) { _lastName = lastName; }

  string email() { return _Email; }
  void setEmail(string email) { _Email = email; }

  string phone() { return _phone; }
  void setPhone(string phone) { _phone = phone; }

  string fullName() { return _firstName + ' ' + _lastName; }
};
