#include <cstdlib>
#pragma Once
#include <iostream>

using namespace std;

class Util {
public:
  enum enCharCase { Small, Capital, Number, Mixed };
  static void Srand() { srand((unsigned)time(NULL)); }

  static int RandomNumber(int start, int end) {
    return (rand() % (end - start + 1)) + start;
  }

  static char GetRandomCharacter(enCharCase charCase) {
    switch (charCase) {
    case enCharCase::Capital:
      return (char)RandomNumber(int('A'), int('Z'));

    case enCharCase::Small:
      return (char)RandomNumber(int('a'), int('z'));

    case enCharCase::Number:
      return (char)RandomNumber('0', '9');

    case enCharCase::Mixed:
      return GetRandomCharacter((enCharCase)RandomNumber(0, 3));
    default:
      return GetRandomCharacter(enCharCase::Mixed);
    }
  }

  static string GenerateWord(enCharCase charCase, int n) {
    string s;
    while (n--) {
      s += GetRandomCharacter(charCase);
    }

    return s;
  }

  static string GenerateKey(enCharCase charCase) {
    string key;
    for (int i = 0; i < 4; i++)
      key += GenerateWord(charCase, 4);

    return key;
  }

  static void GenerateKeys(enCharCase charCase, int n) {
    for (int i = 0; i < n; i++)
      cout << "Key[" << i + 1 << "] : " << GenerateKey(charCase) << '\n';
  }

  static void FillArrayWithRandomNumbers(int arr[], int n, int start, int end) {
    for (int i = 0; i < n; i++) {
      arr[i] = RandomNumber(start, end);
    }
  }

  static void FillArrayWithRandomWords(string arr[], int n, enCharCase charCase,
                                       int l) {
    for (int i = 0; i < n; i++)
      arr[i] = GenerateWord(charCase, l);
  }

  static void FillArrayWithRandomWords(string arr[], int n,
                                       enCharCase charCase) {
    for (int i = 0; i < n; i++)
      arr[i] = GenerateKey(charCase);
  }

  static void ShuffleArray(int arr[], int arrLength) {
    for (int i = 0; i < arrLength; i++) {
      swap(arr[i], arr[RandomNumber(i, arrLength - 1)]);
    }
  }

  static void ShuffleArray(string arr[], int arrLength) {
    for (int i = 0; i < arrLength; i++) {
      swap(arr[i], arr[RandomNumber(i, arrLength - 1)]);
    }
  }

  // swap
  static void Swap(int &x, int &y) {
    int temp = y;
    y = x;
    x = temp;
  }

  static void Swap(double &x, double &y) {
    double temp = y;
    y = x;
    x = temp;
  }

  static void Swap(bool &x, bool &y) {
    bool temp = y;
    y = x;
    x = temp;
  }

  static void Swap(char &x, char &y) {
    char temp = y;
    y = x;
    x = temp;
  }

  static void Swap(string &x, string &y) {
    string temp = y;
    y = x;
    x = temp;
  }

  static string Tabs(int n) {
    string s;
    while (n--)
      s += '\t';

    return s;
  }

  static string EncryptText(string s, int EncryptKey) {
    string encrypted;
    for (int i = 0; i < s.size(); i++) {
      encrypted += char((int)s[i] + EncryptKey);
    }

    return encrypted;
  }

  static string DecryptedText(string s, int EncryptKey) {
    string encrypted;
    for (int i = 0; i < s.size(); i++) {
      encrypted += char((int)s[i] - EncryptKey);
    }

    return encrypted;
  }
};
