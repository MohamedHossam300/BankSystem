# Bank Management System

A console-based **Bank Management System** developed in C++ using object-oriented programming principles. The project provides functionality for managing clients, users, permissions, transactions, and login activity through a structured file-based data storage system.

## Overview

The Bank Management System is designed to simulate the core operations of a banking application through a command-line interface.

The project focuses on applying practical C++ concepts such as **Object-Oriented Programming (OOP), inheritance, encapsulation, file handling, data serialization, permission management, bitwise operations, and modular software design**.

All persistent data is stored in local text files, allowing the application to maintain information between executions without requiring an external database.

## Features

### Client Management

* List all clients
* Find clients
* Add new clients
* Update existing client information
* Delete clients
* Persistent client data storage

### User Management

* Create and manage system users
* Update user information
* Delete users
* Search for users
* Username and password authentication
* User permission management

### Authentication & Authorization

The system provides authentication using a username and password.

Users can be assigned multiple permissions using a **bitmask-based permission system**, allowing several permissions to be efficiently represented within a single integer.

Available permissions include:

* List Clients
* Add New Client
* Delete Client
* Update Client
* Find Client
* Transactions
* Manage Users
* Login Register
* Full Access

### Login Register

The system records login activity, including:

* Date
* Time
* Username
* User permissions

Login records are stored separately and can be retrieved through the application.

### File-Based Data Storage

Instead of relying on an external database, the application uses local text files for persistent storage.

Objects are serialized into delimiter-separated records and reconstructed when the application loads the data.

Example:

```text
FirstName#//#LastName#//#Email#//#Phone#//#Username#//#Password#//#Permissions
```

## Project Structure

```text
BankSystem/
│
├── Core/
│   ├── Client.h
│   ├── User.h
│   └── ...
│
├── Lib/
│   ├── Date.h
│   ├── TimeLib.h
│   ├── stringLib.h
│   ├── InputValidate.h
│   └── ...
│
├── Screen/
│   ├── Screen.h
│   ├── ...
│   └── ...
│
├── Data/
│   ├── Clients.txt
│   ├── Users.txt
│   └── LoginLog.txt
│
├── Global.h
├── main.cpp
└── README.md
```

> The project structure may evolve as development continues.

## Technologies

* **C++**
* Object-Oriented Programming
* File I/O
* Text-file data persistence
* Bitwise operations
* Enumerations
* Static class members
* Inheritance
* Encapsulation

## Object-Oriented Design

The project applies several fundamental OOP concepts.

### Inheritance

The `User` class inherits from the `Person` class:

```cpp
class User : public Person
```

This allows common personal information such as first name, last name, email, and phone number to be shared through the base class.

### Encapsulation

Class data members are kept private and accessed through public member functions.

For example:

```cpp
private:
    string _UserName;
    string _Password;
    int _Permissions;
```

Access is provided through functions such as:

```cpp
UserName()
Password()
Permissions()
```

### Enumerations

Enumerations are used to represent object states and permissions clearly.

For example:

```cpp
enum enMode {
    eEmpty,
    eUpdate,
    eAddNew,
    eDelete
};
```

## Permission System

The permission system uses **bitwise flags**.

For example:

```cpp
eListClients    = 1 << 0,
eAddNewClient   = 1 << 1,
eDeleteClient   = 1 << 2,
eUpdateClient   = 1 << 3,
eFindClient     = 1 << 4,
eTransactions   = 1 << 5,
eManageUsers    = 1 << 6,
eLoginRegister  = 1 << 7
```

Multiple permissions can be combined into a single value using the bitwise OR operator:

```cpp
Permissions = eListClients | eFindClient | eTransactions;
```

A permission can then be checked efficiently:

```cpp
bool CheckPermissions(enPermissions Permission) {
    return ((Permissions() & Permission) == Permission);
}
```

## Data Persistence

The application uses file serialization to convert objects into strings before storing them.

For example, a `User` object can be represented as:

```text
FirstName#//#LastName#//#Email#//#Phone#//#Username#//#Password#//#Permissions
```

When the application reads the file, the record is split into its individual fields and converted back into a C++ object.

This provides persistent storage while keeping the project lightweight and independent of an external database.

## Security

The project applies an **XOR-based encryption mechanism**, where each character of the password is processed using a predefined key before the password is stored in the local data file.

> **Note:** The current encryption mechanism is intended for educational purposes and should not be considered suitable for production banking software. XOR encryption is reversible and does not provide the security guarantees required for protecting real passwords. Production applications should use a dedicated password-hashing algorithm such as Argon2id, bcrypt, or scrypt, together with appropriate security practices.

## Platform Compatibility

> **Linux Supported:** This project is developed and tested primarily on **Linux**. Linux users should be able to compile and run the project using a standard C++ compiler such as **GCC** or **Clang**.

> **Note:** Windows and other operating systems have not been officially tested and may require modifications to the build or file-handling configuration.

## How to Run

### Requirements

* A Linux-based operating system
* A C++ compiler supporting modern C++
* GCC or Clang
* A terminal or C++ IDE

### Compile with GCC

From the project directory:

```bash
g++ main.cpp -o BankSystem
```

Then run:

```bash
./BankSystem
```

### Using Clang

```bash
clang++ main.cpp -o BankSystem
```

Then:

```bash
./BankSystem
```

## Learning Objectives

This project was developed to practice and strengthen practical C++ programming skills, including:

* Object-Oriented Programming
* Class design
* Inheritance
* Encapsulation
* Static class members
* File handling
* Object serialization
* Data validation
* Bitwise operations
* Permission systems
* Authentication
* Modular code organization

## Disclaimer

This project is an **educational banking simulation** created for learning and practicing C++ programming and software design concepts.

It is **not intended for use in real banking or financial systems**.

## AI Disclosure

The **README file is the only part of this project created with the assistance of AI**. It was generated based on the project's source code and structure and reviewed by the project author for accuracy and relevance.

## Author

**Mohamed Hossam**

GitHub: [@MohamedHossam300](https://github.com/MohamedHossam300)

---

⭐ If you find this project useful, feel free to explore the source code and follow its development.
