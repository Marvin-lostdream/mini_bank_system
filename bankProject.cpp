#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cctype>
#include <limits>
#include "inputsLib.h"
#include "myLibString.h"
using namespace std;

enum enMainMenuOption
{
  eShow = 1,
  eAdd = 2,
  eDelete = 3,
  eUpdate = 4,
  eFind = 5,
  eTranaction = 6,
  eManageUsers = 7,
  eLogout = 8
};

enum enPermissions
{
  pShow = 1,
  pAdd = 2,
  pDelete = 4,
  pUpdate = 8,
  pFind = 16,
  pTranaction = 32,
  pManageUsers = 64,
};

enum enTransactions
{
  eDeposit = 1,
  eWithdraw = 2,
  eTotalBalance = 3,
  eBack = 4
};

enum enManageUsers
{
  eList = 1,
  eAddUser = 2,
  eDeleteUser = 3,
  eUpdateUser = 4,
  eFindUser = 5,
  eBackToMain = 6
};

struct stRecord
{
  string AccountNumber;
  string Name;
  string Phone;
  string PinCode;
  double AccountBalance;
  bool MarkForDeleted = false;
};

struct stUser
{
  string username;
  string password;
  short permissions;
  bool markForDelete = false;
};

const string clientsFileName = "ClientsRecord.txt";
const string usersFileName = "Users.txt";
const string delimeter = "#//#";

stUser currentUser;

void login();
void showMainMenu();
void showTransactionScreen();
void showManageUsersScreen();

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
  stRecord client;
  vector<string> lineToVec = myLibString::mySplit(line, separator);
  client.AccountNumber = lineToVec.at(0);
  client.PinCode = lineToVec.at(1);
  client.Name = lineToVec.at(2);
  client.Phone = lineToVec.at(3);
  client.AccountBalance = stod(lineToVec.at(4));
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

stUser converLineToUser(string line, string separator)
{
  stUser user;
  vector<string> vUser = myLibString::mySplit(line, separator);
  user.username = vUser.at(0);
  user.password = vUser.at(1);
  user.permissions = stoi(vUser.at(2));
  return user;
}

string converUserToLine(stUser user, string separator)
{
  string line = "";
  line += user.username + separator;
  line += user.password + separator;
  line += to_string(user.permissions);
  return line;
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
      client = convertLineToRecord(line, delimeter);
      vClients.push_back(client);
    }
    clientsFile.close();
  }
  return vClients;
}

vector<stUser> loadUserFromFile(string fileName)
{
  vector<stUser> vUsers;
  fstream usersFile;
  usersFile.open(fileName, ios::in);
  if (usersFile.is_open())
  {
    string line;
    stUser user;
    while (getline(usersFile, line))
    {
      user = converLineToUser(line, delimeter);
      vUsers.push_back(user);
    }
    usersFile.close();
  }
  return vUsers;
}

short chooseOption()
{
  short answer = 0;
  do
  {
    cout << "Choose What Do you Want to do ? [1 to 8] ?" << endl;
    cin >> answer;
    while (cin.fail())
    {
      cin.clear();
      cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      cout << "Invalid Number , Enter a new One : ";
      cin >> answer;
    }

    if (answer < 1 || answer > 8)
    {
      cout << "===== Out Of Range! =====\n";
    }

  } while (answer < 1 || answer > 8);

  return answer;
}

short chooseTransaction()
{
  short answer = 0;
  do
  {
    answer = inputsLib::readNumber("\nChoose What Do You Want To Do ? [1 to 4] ? ");

    if (answer < 1 || answer > 4)
    {
      cout << "\n===== Out Of Range! =====\n";
    }
  } while (answer < 1 || answer > 4);
  return answer;
}

short chooseManageUserOption()
{
  short answer = 0;
  do
  {
    answer = inputsLib::readNumber("\nChoose What Do You Want To Do ? [1 to 6] ? ");
    if (answer < 1 || answer > 6)
    {
      cout << "\n===== Out Of Range! =====\n";
    }
  } while (answer < 1 || answer > 6);
  return answer;
}

void showAccessDeniedScreen()
{
  cout << "\n_____________________________________________\n";
  cout << "Access denied\nYou don't have permissions to do this\nContact with admin";
  cout << "\n_____________________________________________\n";
}

bool checkAccessPermissions(enPermissions permission)
{
  if (currentUser.permissions == -1)
    return true;

  if ((currentUser.permissions & permission) == permission)
    return true;
  else
    return false;
}

// =============== Execute Main Menu Options ===============

void showClientsList()
{

  if (!checkAccessPermissions(enPermissions::pShow))
  {
    showAccessDeniedScreen();
    return;
  }

  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);

  setWordInCenter("Client List (" + to_string(vClients.size()) + ") Client(s)", 70);
  cout << "_____________________________________________________________________________________\n\n";
  cout << "| " << setw(16) << left << "Accout Number";
  cout << "| " << setw(16) << left << "PIN CODE";
  cout << "| " << setw(16) << left << "Name";
  cout << "| " << setw(16) << left << "Phone";
  cout << "| " << setw(16) << left << "Account Balance";
  cout << "\n_____________________________________________________________________________________\n";
  for (stRecord &client : vClients)
  {
    cout << "| " << setw(16) << left << client.AccountNumber;
    cout << "| " << setw(16) << left << client.PinCode;
    cout << "| " << setw(16) << left << client.Name;
    cout << "| " << setw(16) << left << client.Phone;
    cout << "| " << setw(16) << left << client.AccountBalance << endl;
  }
  cout << "\n_____________________________________________________________________________________\n";
}

void printClientInfo(stRecord client)
{
  cout << "\n---------------------------------\n";
  cout << "\nThe following are the client details " << endl;
  cout << "\nAccount Number : " << client.AccountNumber << endl;
  cout << "PIN CODE : " << client.PinCode << endl;
  cout << "Client Name : " << client.Name << endl;
  cout << "Client Phone : " << client.Phone << endl;
  cout << "Account Balance : " << client.AccountBalance << endl;
  cout << "\n---------------------------------\n";
}

bool findClientByAccNumber(string accountNumber, vector<stRecord> vClients, stRecord &sClient)
{
  for (stRecord &client : vClients)
  {
    if (client.AccountNumber == accountNumber)
    {
      sClient = client;
      return true;
    }
  }
  return false;
}

bool clientExistsByAccountNumber(string accountNumber, vector<stRecord> vClients)
{
  for (stRecord &c : vClients)
  {
    if (c.AccountNumber == accountNumber)
    {
      return true;
    }
  }
  return false;
}

stRecord readNewClient(vector<stRecord> &vClients)
{
  stRecord newClient;
  newClient.AccountNumber = inputsLib::readString("\nEnter Account Number : ");
  while (clientExistsByAccountNumber(newClient.AccountNumber, vClients))
  {
    cout << "\nClient With [" << newClient.AccountNumber << "] Already Exists!\n";
    newClient.AccountNumber = inputsLib::readString("\nEnter Account Number : ");
  }
  newClient.PinCode = inputsLib::readString("\nEnter PIN Code : ");
  newClient.Name = inputsLib::readString("\nEnter Name : ");
  newClient.Phone = inputsLib::readString("\nEnter Phone Number : ");
  cout << "\nEnter Account Balance : ";
  cin >> newClient.AccountBalance;

  return newClient;
}

void saveRecordInFileAfterAdd(string fileName, stRecord clients)
{
  string dataLine = "";
  fstream clientFile;
  clientFile.open(fileName, ios::out | ios::app);
  if (clientFile.is_open())
  {
    dataLine = convertRecordToLine(clients, delimeter);
    clientFile << dataLine << endl;

    clientFile.close();
  }
}

void saveRecordInFile(string fileName, vector<stRecord> vClients)
{
  string dataLine = "";
  fstream clientFile;
  clientFile.open(fileName, ios::out);
  if (clientFile.is_open())
  {
    for (stRecord &c : vClients)
    {
      if (c.MarkForDeleted == false)
      {
        dataLine = convertRecordToLine(c, delimeter);
        clientFile << dataLine << endl;
      }
    }
    clientFile.close();
  }
}

void addNewClient(vector<stRecord> &vClients)
{

  stRecord client = readNewClient(vClients);
  saveRecordInFileAfterAdd(clientsFileName, client);
  vClients.push_back(client);
}

void askForClient()
{

  if (!checkAccessPermissions(enPermissions::pAdd))
  {
    showAccessDeniedScreen();
    return;
  }

  char answer = 'n';
  string line = "";
  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  do
  {

    system("cls");
    cout << "\n------------------------\n";
    setWordInCenter("Add New Client", 24);
    cout << "\n------------------------\n";
    cout << "Adding New Client :\n";

    addNewClient(vClients);
    cout << "Client Added Successfully, Do you want to add more clients ? (y/n)";
    cin >> answer;
  } while (tolower(answer) == 'y');
}

string askForAccountNumber()
{
  string accountNumber = "";
  cout << "\nPlease Enter Account Number : ";
  getline(cin >> ws, accountNumber);
  return accountNumber;
}

bool markForDeleteByAccNumber(string accountNumber, vector<stRecord> &vClients)
{
  for (stRecord &c : vClients)
  {
    if (c.AccountNumber == accountNumber)
    {
      c.MarkForDeleted = true;
      return true;
    }
  }
  return false;
}

bool deleteClientByAccNumber(string accountNumber, vector<stRecord> &vClients)
{
  stRecord client;
  char answer = 'n';
  if (findClientByAccNumber(accountNumber, vClients, client))
  {

    printClientInfo(client);

    cout << "Are You Sure You Want to Delete This Client y/n ? " << endl;
    cin >> answer;
    if (tolower(answer) == 'y')
    {
      markForDeleteByAccNumber(accountNumber, vClients);
      saveRecordInFile(clientsFileName, vClients);

      cout << "\n\nClient Deleted Successfully !";
      return true;
    }
  }
  else
  {
    cout << "\nClient With Account Number (" << accountNumber << ") Not Found!";
  }

  return false;
}

void ShowDeleteClientScreen()
{

  if (!checkAccessPermissions(enPermissions::pDelete))
  {
    showAccessDeniedScreen();
    return;
  }

  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  char answer = 'n';
  string accountNumber = "";
  do
  {
    printHeaderWithMsg("Delete Client Screen");
    accountNumber = askForAccountNumber();
    deleteClientByAccNumber(accountNumber, vClients);
    cout << "Do you want to delete more client ? y/n ? ";
    cin >> answer;
  } while (tolower(answer) == 'y');
}

stRecord changeClientDetails(string accountNumber)
{
  stRecord clientAfterUpdate;
  clientAfterUpdate.AccountNumber = accountNumber;
  clientAfterUpdate.PinCode = inputsLib::readString("\nEnter PIN Code : ");
  clientAfterUpdate.Name = inputsLib::readString("\nEnter Name : ");
  clientAfterUpdate.Phone = inputsLib::readString("\nEnter Phone Number : ");
  cout << "\nEnter Account Balance : ";
  cin >> clientAfterUpdate.AccountBalance;
  return clientAfterUpdate;
}

bool updateClientByAccNumber(string accountNumber, vector<stRecord> &vClients)
{
  stRecord tempClient;
  char answer = 'n';
  if (findClientByAccNumber(accountNumber, vClients, tempClient))
  {
    printClientInfo(tempClient);

    cout << "Are You Sure You Want to Update This Client y/n ? " << endl;
    cin >> answer;
    if (tolower(answer) == 'y')
    {
      for (stRecord &client : vClients)
      {
        if (client.AccountNumber == accountNumber)
        {
          client = changeClientDetails(accountNumber);
          break;
        }
      }
      saveRecordInFile(clientsFileName, vClients);
      cout << "\n\nClient Updated Successfully !";
      return true;
    }
  }
  else
  {
    cout << "\nClient With Account Number (" << accountNumber << ") Not Found!";
  }

  return false;
}

bool depositBalanceToClientByAccountNumbe(vector<stRecord> &vClients, string accountNumber, double amount)
{
  char answer = 'n';
  cout << "Are you sure you want to perform this transaction ? y/n ? ";
  cin >> answer;
  if (tolower(answer) == 'y')
  {
    for (stRecord &c : vClients)
    {
      if (c.AccountNumber == accountNumber)
      {
        c.AccountBalance += amount;
        saveRecordInFile(clientsFileName, vClients);
        printf("Done successfully, new balance : %.0f ", c.AccountBalance);
        return true;
      }
    }
  }
  return false;
}

void ShowUpdateClientScreen()
{

  if (!checkAccessPermissions(enPermissions::pUpdate))
  {
    showAccessDeniedScreen();
    return;
  }

  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  string accountNumber = "";
  printHeaderWithMsg("Update Client Screen");
  accountNumber = askForAccountNumber();
  updateClientByAccNumber(accountNumber, vClients);
}

void ShowFindClientScreen()
{
  if (!checkAccessPermissions(enPermissions::pFind))
  {
    showAccessDeniedScreen();
    return;
  }

  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);

  char answer = 'n';
  string accountNumber = "";
  stRecord client;
  do
  {
    system("Cls");
    printHeaderWithMsg("Find Client Screen");
    accountNumber = askForAccountNumber();
    if (findClientByAccNumber(accountNumber, vClients, client))
    {
      printClientInfo(client);
    }
    cout << "\nDo you want to Find more client ? y/n ? ";
    cin >> answer;
  } while (tolower(answer) == 'y');
}

// =============== Execute Transaction Options ===============

void showDepositScreen()
{
  stRecord client;
  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  printHeaderWithMsg("Deposit Screen");
  string accountNumber = askForAccountNumber();
  while (!findClientByAccNumber(accountNumber, vClients, client))
  {
    cout << "\nClient With Account Number (" << accountNumber << ") Not Found!";
    accountNumber = askForAccountNumber();
  }
  printClientInfo(client);

  double Amount = 0;
  cout << "\nPlease Enter Deposit Amount : ";
  cin >> Amount;
  depositBalanceToClientByAccountNumbe(vClients, accountNumber, Amount);
}

void showWithdrawScreen()
{
  stRecord client;
  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  printHeaderWithMsg("Withdraw Screen");
  string accountNumber = askForAccountNumber();
  while (!findClientByAccNumber(accountNumber, vClients, client))
  {
    cout << "\nClient With Account Number (" << accountNumber << ") Not Found!";
    accountNumber = askForAccountNumber();
  }
  printClientInfo(client);
  double Amount = 0;
  cout << "\nPlease Enter Withdraw Amount : ";
  cin >> Amount;
  while (Amount > client.AccountBalance)
  {
    cout << "\nAmount Exceeds the balance, you can withdraw up to : " << client.AccountBalance << endl;
    cout << "Please enter another amount? ";
    cin >> Amount;
  }
  depositBalanceToClientByAccountNumbe(vClients, accountNumber, Amount * -1);
}

void showTotalBalance()
{
  vector<stRecord> vClients = loadClientsFromFile(clientsFileName);
  double totalBalance = 0;
  setWordInCenter("Client List (" + to_string(vClients.size()) + ") Client(s)", 70);
  cout << "_____________________________________________________________________________________\n\n";
  cout << "| " << setw(16) << left << "Accout Number";
  cout << "| " << setw(28) << left << "Name";
  cout << "| " << setw(16) << left << "Account Balance";
  cout << "\n_____________________________________________________________________________________\n";
  for (stRecord &client : vClients)
  {
    cout << "| " << setw(16) << left << client.AccountNumber;
    cout << "| " << setw(28) << left << client.Name;
    cout << "| " << setw(16) << left << client.AccountBalance << endl;
    totalBalance += client.AccountBalance;
  }
  cout << "\n_____________________________________________________________________________________\n";
  setWordInCenter("Total Balance = " + to_string(totalBalance), 85);
}

void goBackWithMsg(string msg)
{
  cout << "\n\nPress Any Key To Go Back To " + msg + " ...";
  system("pause>0");
}

// ===============  Execute Manage Users Menu ===============

string askForUsername(string msg)
{
  string username;
  cout << msg << endl;
  getline(cin >> ws, username);
  return username;
}

void addUserToFile(string filename, stUser user)
{
  fstream usersFile;
  string dataLine;
  usersFile.open(filename, ios::out | ios::app);
  if (usersFile.is_open())
  {
    dataLine = converUserToLine(user, delimeter);
    usersFile << dataLine << endl;
    usersFile.close();
  }
}

void saveUserAfterEdit(string filename, vector<stUser> vUsers)
{
  fstream usersFile;
  string dataLine = "";
  usersFile.open(filename, ios::out);
  if (usersFile.is_open())
  {
    for (stUser &usr : vUsers)
    {
      if (usr.markForDelete == false)
      {
        dataLine = converUserToLine(usr, delimeter);
        usersFile << dataLine << endl;
      }
    }
    usersFile.close();
  }
}

void printUserInfo(stUser user)
{
  cout << "\n---------------------------------\n";
  cout << "\nThe following are the User details " << endl;
  cout << "\nUsername : " << user.username << endl;
  cout << "Password : " << user.password << endl;
  cout << "Permissions : " << user.permissions << endl;
  cout << "\n---------------------------------\n";
}

bool findUserByUsername(string username, vector<stUser> vUsers, stUser &user)
{
  for (stUser &usr : vUsers)
  {
    if (usr.username == username)
    {
      user = usr;
      return true;
    }
  }
  return false;
}

bool isUserExistsByUsername(string usernme)
{
  fstream usersFile;
  usersFile.open(usersFileName, ios::in);
  if (usersFile.is_open())
  {
    string line;
    stUser currentUser;
    while (getline(usersFile, line))
    {
      currentUser = converLineToUser(line, delimeter);
      if (currentUser.username == usernme)
      {
        usersFile.close();
        return true;
      }
    }
    usersFile.close();
  }
  return false;
}

short givePermissionsToUser()
{
  short permissions = 0;
  char answer = 'n';
  char answerToGive = 'n';
  cout << "\nDo you want to give full access ? (y/n) : ";
  cin >> answer;
  if (tolower(answer) == 'y')
  {
    permissions += -1;
    return permissions;
  }

  if (tolower(answer) == 'n')
  {
    cout << "\nDo you want to give access to : " << endl;
    cout << "\nShow Clients List (y/n) : ";
    cin >> answerToGive;
    if (tolower(answerToGive) == 'y')
    {
      permissions += enPermissions::pShow;
    }

    cout << "\nAdd New Client (y/n) : ";
    cin >> answerToGive;
    if (tolower(answerToGive) == 'y')
    {
      permissions += enPermissions::pAdd;
    }

    cout << "\nDelete Client (y/n) : ";
    cin >> answerToGive;
    if (tolower(answerToGive) == 'y')
    {
      permissions += enPermissions::pDelete;
    }

    cout << "\nUpdate Client (y/n) : ";
    cin >> answerToGive;
    if (tolower(answerToGive) == 'y')
    {
      permissions += enPermissions::pUpdate;
    }

    cout << "\nFind Client (y/n) : ";
    cin >> answerToGive;
    if (tolower(answerToGive) == 'y')
    {
      permissions += enPermissions::pFind;
    }

    cout << "\nTranaction (y/n) : ";
    cin >> answerToGive;
    if (tolower(answerToGive) == 'y')
    {
      permissions += enPermissions::pTranaction;
    }

    cout << "\nManage Users (y/n) : ";
    cin >> answerToGive;
    if (tolower(answerToGive) == 'y')
    {
      permissions += enPermissions::pManageUsers;
    }
  }

  return permissions;
}

stUser readNewUser()
{
  vector<stUser> vUsers = loadUserFromFile(usersFileName);
  stUser newUser;
  newUser.username = inputsLib::readString("\nEnter Username : ");
  while (isUserExistsByUsername(newUser.username))
  {
    cout << "\nUser With [" + newUser.username + " ] is already exists, ";
    newUser.username = inputsLib::readString("enter another username : ");
  }
  newUser.password = inputsLib::readString("\nEnter Password : ");
  newUser.permissions = givePermissionsToUser();
  return newUser;
}

void showUsersList()
{
  vector<stUser> vUsers = loadUserFromFile(usersFileName);
  setWordInCenter("Users List (" + to_string(vUsers.size()) + ") User(s)", 70);
  cout << "_____________________________________________________________________________________\n\n";
  cout << "| " << setw(16) << left << "Username";
  cout << "| " << setw(16) << left << "Password";
  cout << "| " << setw(16) << left << "Permissions";
  cout << "\n_____________________________________________________________________________________\n";
  for (stUser &user : vUsers)
  {
    cout << "| " << setw(16) << left << user.username;
    cout << "| " << setw(16) << left << user.password;
    cout << "| " << setw(16) << left << user.permissions << endl;
  }
  cout << "\n_____________________________________________________________________________________\n";
}

void addNewUser()
{
  stUser newUser;
  newUser = readNewUser();
  addUserToFile(usersFileName, newUser);
}

void askNewUser()
{
  char answer = 'n';
  do
  {
    system("cls");
    printHeaderWithMsg("Add New User Screen");
    cout << "Adding new User : " << endl;
    addNewUser();
    cout << "User Add Successfully, do yu want to add more ? (y/n) : ";
    cin >> answer;
  } while (tolower(answer) == 'y');
}

bool markUserForDelete(string username, vector<stUser> &vUsers)
{
  for (stUser &usr : vUsers)
  {
    if (usr.username == username)
    {
      usr.markForDelete = true;
      return true;
    }
  }
  return false;
}

bool deleteUserByUsername(string username, vector<stUser> &vUsers)
{
  char answer = 'n';
  stUser user;

  if (username == "Admin")
  {
    cout << "\nYou can't Delete Admin !" << endl;
    return false;
  }

  if (!findUserByUsername(username, vUsers, user))
  {
    cout << "\nUser With [" << username << "] Not Found !" << endl;
    return false;
  }

  printUserInfo(user);
  cout << "Are You Sure You want Delete This User ? (y/n) : ";
  cin >> answer;
  if (tolower(answer) == 'y')
  {
    markUserForDelete(username, vUsers);
    saveUserAfterEdit(usersFileName, vUsers);

    vUsers = loadUserFromFile(usersFileName);
    cout << "\n\nUser Deleted Successfully !";
    return true;
  }

  return false;
}

void showDeleteUserScreen()
{
  char answer = 'n';
  vector<stUser> vUsers = loadUserFromFile(usersFileName);
  string username;
  do
  {
    system("cls");
    printHeaderWithMsg("Delete User Screen");
    username = askForUsername("Please Enter Username : ");
    deleteUserByUsername(username, vUsers);

    cout << "Do you want to delete more users ? y/n ? ";
    cin >> answer;
  } while (tolower(answer) == 'y');
}

bool updateUserByUsername(string username, vector<stUser> &vUsers)
{
  char answer = 'n';
  stUser user;
  if (findUserByUsername(username, vUsers, user))
  {
    printUserInfo(user);
    cout << "Are you sure you want update this user ? (y/n) : ";
    cin >> answer;
    if (tolower(answer) == 'y')
    {
      for (stUser &usr : vUsers)
      {
        if (usr.username == username)
        {
          usr.password = inputsLib::readString("Enter new password : ");
          usr.permissions = givePermissionsToUser();
        }
      }
      cout << "\n\nUser Updated Successfully !";
      saveUserAfterEdit(usersFileName, vUsers);
      return true;
    }
  }
  else
  {
    cout << "\nUser With (" << username << ") Not Found!";
  }
  return false;
}

void showUpdateUserScreen()
{
  char answer = 'n';
  vector<stUser> vUsers = loadUserFromFile(usersFileName);
  string username;
  do
  {
    system("cls");
    printHeaderWithMsg("Update User Screen");

    username = askForUsername("Please Enter Username : ");

    updateUserByUsername(username, vUsers);
    cout << "\nDo you want to update more users ? y/n ? ";
    cin >> answer;
  } while (tolower(answer) == 'y');
}

void showFindUserScreen()
{

  char answer = 'n';
  vector<stUser> vUsers = loadUserFromFile(usersFileName);
  stUser user;
  string username;
  do
  {
    system("cls");
    printHeaderWithMsg("Find User Screen");

    username = askForUsername("Please Enter Username : ");

    if (findUserByUsername(username, vUsers, user))
    {
      printUserInfo(user);
    }
    else
    {
      cout << "\nUser With (" << username << ") Not Found!";
    }

    cout << "\nDo you want to find another user ? y/n ? ";
    cin >> answer;
  } while (tolower(answer) == 'y');
}

// =========== Execution section ===========

void executeSelectedOption(enMainMenuOption option)
{

  switch (option)
  {
  case enMainMenuOption::eShow:
  {
    system("cls");
    showClientsList();
    goBackWithMsg("Main Menu");
    break;
  }
  case enMainMenuOption::eAdd:
  {
    system("cls");
    askForClient();
    goBackWithMsg("Main Menu");
    break;
  }
  case enMainMenuOption::eDelete:
  {

    system("cls");
    ShowDeleteClientScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enMainMenuOption::eUpdate:
  {
    system("cls");
    ShowUpdateClientScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enMainMenuOption::eFind:
  {
    system("cls");
    ShowFindClientScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enMainMenuOption::eTranaction:
  {
    system("cls");
    showTransactionScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enMainMenuOption::eManageUsers:
  {
    system("cls");
    showManageUsersScreen();
    goBackWithMsg("Main Menu");
    break;
  }
  case enMainMenuOption::eLogout:
  {
    system("cls");
    break;
  }
  }
}

void executeTransactionOption(enTransactions transaction, stUser user)
{
  switch (transaction)
  {
  case enTransactions::eDeposit:
  {
    system("cls");
    showDepositScreen();
    break;
  }
  case enTransactions::eWithdraw:
  {
    system("cls");
    showWithdrawScreen();
    break;
  }
  case enTransactions::eTotalBalance:
  {
    system("cls");
    showTotalBalance();
    break;
  }
  case enTransactions::eBack:
  {
    system("cls");
    break;
  }
  }
}

void executeManageUsers(enManageUsers option)
{
  switch (option)
  {
  case enManageUsers::eList:
  {
    system("cls");
    showUsersList();
    goBackWithMsg("Manage User Menu");
    break;
  }
  case enManageUsers::eAddUser:
  {
    askNewUser();
    goBackWithMsg("Manage User Menu");
    break;
  }
  case enManageUsers::eDeleteUser:
  {
    showDeleteUserScreen();
    goBackWithMsg("Manage User Menu");
    break;
  }
  case enManageUsers::eUpdateUser:
  {
    showUpdateUserScreen();
    goBackWithMsg("Manage User Menu");
    break;
  }
  case enManageUsers::eFindUser:
  {
    showFindUserScreen();
    goBackWithMsg("Manage User Menu");
    break;
  }
  }
}

void showMainMenu()
{
  while (true)
  {
    system("cls");
    cout << "==============================================\n";
    setWordInCenter("Main Menu Options", 46);
    cout << "==============================================\n";
    cout << "\t" << "[1] Show Client List." << endl;
    cout << "\t" << "[2] Add New Client." << endl;
    cout << "\t" << "[3] Delete Client." << endl;
    cout << "\t" << "[4] Update Client Info." << endl;
    cout << "\t" << "[5] Find Client." << endl;
    cout << "\t" << "[6] Transaction." << endl;
    cout << "\t" << "[7] Manage Users." << endl;
    cout << "\t" << "[8] Logout." << endl;
    cout << "==============================================\n";

    enMainMenuOption option = enMainMenuOption(chooseOption());

    if (option == enMainMenuOption::eLogout)
    {
      break;
    }

    executeSelectedOption(option);
  }
}

void showTransactionScreen()
{

  if (!checkAccessPermissions(enPermissions::pTranaction))
  {
    showAccessDeniedScreen();
    return;
  }

  while (true)
  {
    system("cls");
    cout << "==============================================\n";
    setWordInCenter("Transaction Menu Screen", 46);
    cout << "==============================================\n";
    cout << "\t" << "[1] Deposit." << endl;
    cout << "\t" << "[2] Withdraw." << endl;
    cout << "\t" << "[3] Total Balance." << endl;
    cout << "\t" << "[4] Main Menu." << endl;
    cout << "==============================================\n";

    enTransactions transactionOption = enTransactions(chooseTransaction());

    if (transactionOption == enTransactions::eBack)
    {
      break;
    }

    executeTransactionOption(transactionOption, currentUser);
  }
}

void showManageUsersScreen()
{

  if (!checkAccessPermissions(enPermissions::pManageUsers))
  {
    showAccessDeniedScreen();
    return;
  }

  while (true)
  {
    system("cls");
    cout << "==============================================\n";
    setWordInCenter("Manage Users Menu Screen", 46);
    cout << "==============================================\n";
    cout << "\t" << "[1] List Users." << endl;
    cout << "\t" << "[2] Add User." << endl;
    cout << "\t" << "[3] Delete User." << endl;
    cout << "\t" << "[4] Update User." << endl;
    cout << "\t" << "[5] Find User." << endl;
    cout << "\t" << "[6] Main Menu." << endl;
    cout << "==============================================\n";

    enManageUsers manageUserOption = enManageUsers(chooseManageUserOption());

    if (manageUserOption == enManageUsers::eBackToMain)
    {
      break;
    }

    executeManageUsers(manageUserOption);
  }
}

// ============= For Authenticate =============

bool findUserAccount(string username, string password, stUser &user)
{
  vector<stUser> vUsers = loadUserFromFile(usersFileName);
  for (stUser &usr : vUsers)
  {
    if (usr.username == username && usr.password == password)
    {
      user = usr;
      return true;
    }
  }
  return false;
}

bool loadUserInfo(string username, string password)
{
  if (findUserAccount(username, password, currentUser))
    return true;
  else
    return false;
}

void login()
{
  while (true)
  {

    bool loginFaild = false;
    string username, password;
    do
    {
      system("cls");
      printHeaderWithMsg("Login screen");
      if (loginFaild)
      {
        cout << "Invlaid Username/Password!\n";
      }

      cout << "\nEnter Username : ";
      cin >> username;

      cout << "\nEnter Password : ";
      cin >> password;

      loginFaild = !loadUserInfo(username, password);

    } while (loginFaild);

    showMainMenu();
  }
}

int main()
{

  login();

  return 0;
}
