# mini bank system (c++)

A mini bank system built as practical project while learning C++.
It applies arrays , strings , structs and file handling in a real-world context
and now includes an ATM program sharing the same client data file

## Features
- Staff login with username/password and permissions
- Client management (Add , Delete , Update , Find)
- Transactions (Deposit , Withdraw , Total Balance)
- ATM : client login by account number/ PIN CODE
- Persistent storage using a text file

## Project Structure
- `bankProject.cpp` — main source file
- `atmProject.cpp` — ATM main source
- `inputsLib.h` — input utility header
- `myLibString.h` — string utility header
- `myMathLib.h` — Math utility header


## How to Run
1. Make sure all files are in the same directory.
2. Default login : ```
   Bank system ->  username = Admin, password = 1234
   ATM system -> account number + PIN ```
3. Compile:
   ```bash
   g++ bankProject.cpp -o bank
   g++ atmProject.cpp -o atm


