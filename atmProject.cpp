#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cctype>
#include "inputsLib.h"
#include "myLibString.h"
using namespace std;

struct stRecord
{
  string AccountNumber;
  string Name;
  string Phone;
  string PinCode;
  double AccountBalance;
};

enum enAtmMenuOptions
{
  eQuickWithdraw = 1,
  eNormalWithdraw = 2,
  eDeposit = 3,
  eShowBalance = 4,
  eExit = 5,
};

string clientsFileName = "ClientsRecord.txt";
string delimiter = "#//#";

stRecord currentClient;

void setWordInCenter(string text, short width)
{
  short totalWidth = width - text.length();
  short rightWidth = totalWidth / 2;
  short leftWidth = totalWidth - rightWidth;
  cout << setw(leftWidth) << "" << text << setw(rightWidth) << "" << endl;
}

void printHeaderWithMsg(string msg)
{
  system("cls");
  cout << "\n---------------------------------\n";
  setWordInCenter(msg, 33);
  cout << "\n---------------------------------\n";
}

stRecord convertLineToRecord(string line, string separator)
{

  vector<string> lineToVec = myLibString::mySplit(line, separator);
  stRecord client;
  client.AccountNumber = lineToVec[0];
  client.PinCode = lineToVec[1];
  client.Name = lineToVec[2];
  client.Phone = lineToVec[3];
  client.AccountBalance = stod(lineToVec[4]);
  return client;
}

string convertRecordToLine(stRecord client, string separator)
{
  string line = "";
  line += client.AccountNumber + separator;
  line += client.PinCode + separator;
  line += client.Name + separator;
  line += client.Phone + separator;
  line += to_string(client.AccountBalance);
  return line;
}

void goBackWithMsg(string msg = "")
{
  cout << "\n\nPress Any Key To continue " + msg + " ...";
  system("pause>0");
}

vector<stRecord> loadClientsFromFile(string fileName)
{
  vector<stRecord> vClients;
  fstream clientsFile;
  clientsFile.open(fileName, ios::in);
  if (clientsFile.is_open())
  {
    string line;
    stRecord client;
    while (getline(clientsFile, line))
    {
      client = convertLineToRecord(line, delimiter);
      vClients.push_back(client);
    }
    clientsFile.close();
  }
  return vClients;
}

void saveRecordInFile(string fileName, vector<stRecord> vClients)
{
  string dataLine = "";
  fstream clientsFile;
  clientsFile.open(fileName, ios::out);
  if (clientsFile.is_open())
  {
    for (stRecord &client : vClients)
    {
      dataLine = convertRecordToLine(client, delimiter);
      clientsFile << dataLine << endl;
    }
    clientsFile.close();
  }
}

short chooseOption()
{
  short answer = 0;
  do
  {
    answer = inputsLib::readNumber("\nChoose What Do You Want To Do ? [1 to 5] ? ");
    if (answer < 1 || answer > 5)
    {
      cout << "\n===== Out Of Range! =====\n";
    }
  } while (answer < 1 || answer > 5);
  return answer;
}

// Execute ATM Menu Option

bool depositBalanceToClient(string accountNumber, vector<stRecord> &vClients, double amount)
{
  char answer = 'n';
  cout << "Do you want to do this transaction (y/n) ? ";
  cin >> answer;

  if (tolower(answer) == 'y')
  {
    for (stRecord &client : vClients)
    {
      if (client.AccountNumber == accountNumber)
      {
        client.AccountBalance += amount;
        saveRecordInFile(clientsFileName, vClients);
        printf("Done successfully, new balance : %.0f ", client.AccountBalance);
        return true;
      }
    }
  }
  return false;
}

void showDepositScreen()
{
  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  printHeaderWithMsg("Deposit Screen");
  double amount = 0;
  cout << "Enter a positive deposit amount : ";
  cin >> amount;
  if (depositBalanceToClient(currentClient.AccountNumber, vClients, amount))
  {
    currentClient.AccountBalance += amount;
  }
}

int readWithdrawAmount()
{
  int amount = 0;
  do
  {
    cout << "Enter an amount multiply of 5's : ";
    cin >> amount;
  } while ((amount % 5 != 0));

  return amount;
}

void performNormalWithdrawOption()
{
  int withdrawAmount = readWithdrawAmount();

  if (withdrawAmount > currentClient.AccountBalance)
  {
    cout << "\nThe amount exceeds your balance, Make another choice  !\n";
    goBackWithMsg("");
    return;
  }

  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  if (depositBalanceToClient(currentClient.AccountNumber, vClients, withdrawAmount * -1))
  {
    currentClient.AccountBalance -= withdrawAmount;
  }
}

void showWithdrawScreen()
{

  printHeaderWithMsg("Withdraw Screen");
  performNormalWithdrawOption();
}

short readQuickWithdrawOption()
{
  short choice = 0;
  while (choice < 1 || choice > 9)
  {
    cout << "\nChoose what to do from [1] to [9] : ";
    cin >> choice;
  }
  return choice;
}

short getQuickWithdrawBalance(short quickWithdrawOption)
{
  switch (quickWithdrawOption)
  {
  case 1:
    return 20;
  case 2:
    return 50;
  case 3:
    return 100;
  case 4:
    return 200;
  case 5:
    return 400;
  case 6:
    return 600;
  case 7:
    return 800;
  case 8:
    return 1000;

  default:
    return 0;
  }
}

void performQuickWithdrawOption(short quickWithdrawOption)
{
  if (quickWithdrawOption == 9)
  {
    return;
  }

  short withdrawBalance = getQuickWithdrawBalance(quickWithdrawOption);
  if (withdrawBalance > currentClient.AccountBalance)
  {
    cout << "\nThe amount exceeds your balance, Make another choice  !\n";
    goBackWithMsg("");
    return;
  }

  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  if (depositBalanceToClient(currentClient.AccountNumber, vClients, withdrawBalance * -1))
  {
    currentClient.AccountBalance -= withdrawBalance;
  }
}

void showQuickWithdrawScreen()
{
  printHeaderWithMsg("Quick Withdraw Screen");
  cout << setw(18) << left << "[1] 20" << "\t[2] 50" << endl;
  cout << setw(18) << left << "[3] 100" << "\t[4] 200" << endl;
  cout << setw(18) << left << "[5] 400" << "\t[6] 600" << endl;
  cout << setw(18) << left << "[7] 800" << "\t[8] 1000" << endl;
  cout << setw(18) << left << "[9] Exit " << endl;
  cout << "Your Balance is " << currentClient.AccountBalance << endl;

  performQuickWithdrawOption(readQuickWithdrawOption());
}

void showAccountBalanceScreen()
{
  cout << "=================================\n";
  setWordInCenter("Check Balance Screen", 33);
  cout << "\n=================================\n";
  cout << "Your Balance is " << currentClient.AccountBalance << endl;
}

void executeATMoptions(enAtmMenuOptions option)
{
  switch (option)
  {
  case enAtmMenuOptions::eDeposit:
  {
    system("cls");
    showDepositScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enAtmMenuOptions::eShowBalance:
  {
    system("cls");
    showAccountBalanceScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enAtmMenuOptions::eNormalWithdraw:
  {
    system("cls");
    showWithdrawScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enAtmMenuOptions::eQuickWithdraw:
  {
    system("cls");
    showQuickWithdrawScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enAtmMenuOptions::eExit:
  {
    break;
  }
  }
}

void showATMMenu()
{
  while (true)
  {
    system("cls");
    cout << "==============================================\n";
    setWordInCenter("Manage Users Menu Screen", 46);
    cout << "==============================================\n";
    cout << "\t" << "[1] Quick Withdraw." << endl;
    cout << "\t" << "[2] Normal Withdraw." << endl;
    cout << "\t" << "[3] Deposit." << endl;
    cout << "\t" << "[4] Account Balance." << endl;
    cout << "\t" << "[5] Exit." << endl;
    cout << "==============================================\n";

    enAtmMenuOptions option = enAtmMenuOptions(chooseOption());

    if (option == enAtmMenuOptions::eExit)
    {
      break;
    }

    executeATMoptions(option);
  }
}

// ============ Validate login credentials ============

bool findClientByAccNumAndPin(string accountNumber, string pinCode, stRecord &client)
{
  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  for (stRecord &c : vClients)
  {
    if (c.AccountNumber == accountNumber && c.PinCode == pinCode)
    {
      client = c;
      return true;
    }
  }
  return false;
}

bool loadClientInfo(string accountNumber, string pinCode)
{
  if (findClientByAccNumAndPin(accountNumber, pinCode, currentClient))
    return true;
  else
    return false;
}

void login()
{
  bool loginFaild = false;
  string accountNumber, pinCode;
  do
  {
    system("cls");
    printHeaderWithMsg("Login Screen");

    if (loginFaild)
    {
      cout << "Invalid Username/Password!\n";
    }

    cout << "Enter Account Number : ";
    cin >> accountNumber;
    cout << "Enter Pin Code : ";
    cin >> pinCode;
    loginFaild = !loadClientInfo(accountNumber, pinCode);
  } while (loginFaild);

  showATMMenu();
}

int main()
{
  login();

  return 0;
}