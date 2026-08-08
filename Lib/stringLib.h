#pragma once

#include <iostream>
#include <vector>

using namespace std;

class stringLib {
public:
  static vector<string> split(string s, string separator) {
    vector<string> vWords;

    int lastSeparator = 0;

    while ((lastSeparator = s.find(separator)) != string::npos) {
      string word = s.substr(0, lastSeparator);
      if (word != "") {
        vWords.push_back(word);
      }
      s.erase(0, lastSeparator + separator.size());
    }

    if (s != "")
      vWords.push_back(s);

    return vWords;
  }

  static string Encrypt(const string &p, char key) {
    string encrypted;

    for (char c : p)
      encrypted.push_back(char(c ^ key));

    return encrypted;
  }

  static string Decrypt(string &p, int key) {

    string decrypted;
    for (char c : p)
      decrypted.push_back(char(c ^ key));

    return decrypted;
  }
};
