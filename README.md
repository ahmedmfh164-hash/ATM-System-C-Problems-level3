# ATM-System-C-Problems-level3
# ATM System (C++)

## Overview

This project is a simple **ATM Simulation System** written in **C++**.
The system allows bank clients to log in using their **Account Number** and **PIN Code**, then perform basic ATM operations such as withdrawing money, depositing money, and checking their balance.

Client data is stored in a **text file** and the program reads and updates this file whenever transactions occur.

---

## Features

* Client login using **Account Number and PIN**
* **Quick Withdraw** with predefined amounts
* **Normal Withdraw** with custom amount
* **Deposit money**
* **Check account balance**
* **Logout and re-login**
* Automatic update of the client data file after every transaction

---

## Project Structure

```
ATM-System
│
├── main.cpp
├── Bank Clients.txt
└── README.md
```

### Bank Clients.txt

This file stores all client records using the following format:

```
AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance
```

Example:

```
A100#//#1234#//#Ahmed Mohamed#//#01012345678#//#5000
A200#//#4321#//#Ali Hassan#//#01098765432#//#3000
```

---

## ATM Main Menu

After successful login, the user will see the following menu:

```
ATM Main Menu
--------------------------------
1. Quick Withdraw
2. Normal Withdraw
3. Deposit
4. Check Balance
5. Logout
```

---

## Quick Withdraw Options

```
1  -> 50
2  -> 100
3  -> 200
4  -> 400
5  -> 500
6  -> 600
7  -> 800
8  -> 1000
9  -> Exit
```

---

## Technologies Used

* C++
* File Handling (fstream)
* Vectors
* Structs
* Enums
* Console-based interface

---

## How the System Works

1. The program loads client data from **Bank Clients.txt**.
2. The user logs in using **Account Number and PIN**.
3. After login, the ATM menu appears.
4. The user chooses an operation:

   * Withdraw money
   * Deposit money
   * Check balance
5. After each transaction, the program **updates the file automatically**.

---

## Example Workflow

```
Login Screen
Enter Account Number: A100
Enter Pin Code: 1234

ATM Main Menu
1. Quick Withdraw
2. Normal Withdraw
3. Deposit
4. Check Balance
5. Logout
```

---

## Author

Ahmed Mohamed
