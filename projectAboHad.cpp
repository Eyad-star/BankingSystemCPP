#include<iostream>
#include<ctime>
#include<cstdlib>
#include<vector>
#include<iomanip>
#include<string>
#include<fstream>
using namespace std;
const string ClientFileName = "D:\\program\\Corse7\\BankProject\\ClientData.txt";
const string UsersFileName = "D:\\program\\Corse7\\BankProject\\UserSystem.txt";
const string CurrentUserFile = "D:\\program\\Corse7\\BankProject\\CurrentUser.txt";
void ShowMainMenue();

void PrintShow(string Message);

enum enPermission{

  pListClient = 1, pAddClient = 2,
  pUpdateClient = 4,
  pDeleteClient = 8, pFindClient = 16,
  pTransaction = 32, pManagerClient = 64,
  
  eAll = -1
};
string ReadText(string Text);

struct stClient
{
    string AccountNumber;
    string PincCode;
    string Name;
    string Phone;
    double Accountbalance;
    bool MarkForDelete = false;
};
void PrintClientCard(stClient Client);
struct stUsers
{
    string Name = "";
    string PassWord = "";
    short Permissions = 0;
};
string ConvertRecordToLineForUsers(const stUsers& User);
stClient ConvertLinetoRecord(string Line, string Seperator);
void AddNewClient();
string ConvertRecordToLine(stClient Client, string Seprator);
bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
    vector<stClient> vClients;

    fstream MyFile;

    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line = "";
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line, "#//#");
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;

            }
            vClients.push_back(Client);

        }
        MyFile.close();

    }

    return false;
}
stClient ReadClient()
{
    stClient Client;

    cout << "Enter  Name  : \n";
    getline(cin >> ws, Client.Name);

    cout << "\nEnter  pincode \n";
    getline(cin, Client.PincCode);

    cout << "\nenter accountNumebr \n";
    getline(cin, Client.AccountNumber);
    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientFileName))
    {
        cout << "\nClient with [" << Client.AccountNumber << "] already exisit, enter anthor account";
    }


    cout << "\nEnter phone \n";
    getline(cin, Client.Phone);

    cout << "\nEnter Accountbalance \n";
    cin >> Client.Accountbalance;
    cin.ignore();


    return Client;
}
bool FindClientByAccountNumber(string AccountNumber, const vector<stClient>& vClient, stClient& Client)
{
    // vector<stClient> vClient = LoadClientsDataFromFile(ClientFileName);
    for (const stClient& C : vClient)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }

    }

    return false;

}
void PrintClientCard(stClient Client)
{
    cout << "\nThe following are the clinet details:\n";
    cout << "--------------------------------------\n";
    cout << "\nAccountNumber :" << Client.AccountNumber;
    cout << "\nName :" << Client.Name;
    cout << "\nPhone :" << Client.Phone;
    cout << "\nPinCode :" << Client.PincCode;
    cout << "\nAccountbalance :" << Client.Accountbalance;
    cout << "\n--------------------------------------\n";
}
vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short Pos = 0;

    string sWord;
    while ((Pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, Pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, Pos + Delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }



    return vString;


}
stClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    stClient Client;
    vector<string>vClientsData;
    vClientsData = SplitString(Line, Seperator);
    Client.AccountNumber = vClientsData[0];
    Client.PincCode = vClientsData[1];
    Client.Name = vClientsData[2];
    Client.Phone = vClientsData[3];
    Client.Accountbalance = stod(vClientsData[4]);


    return Client;
}
stUsers ConvertLineToRecordForUsers(string Line, string Seperator = "#//#")
{
    stUsers User;
    vector<string> vUserData = SplitString(Line, Seperator);

    User.Name = vUserData[0];
    User.PassWord = vUserData[1];
    User.Permissions = stoi(vUserData[2]);

    return User;
}
void PrintClientRecord(stClient Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;
    cout << "| " << left << setw(10) << Client.PincCode;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.Phone;
    cout << "| " << left << setw(12) << Client.Accountbalance;


}
void PrintClientRecordMini(stClient Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.Accountbalance;
}
vector<stClient> LoadClientsDataFromFile(string FileName)
{
    vector <stClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();

    }

    return vClients;
}

vector<stUsers> LoadUsersFromFile(string NameFileUsers)
{

    vector <stUsers> vUsers;
    fstream MyFile;
    MyFile.open(NameFileUsers, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stUsers User;

        while (getline(MyFile, Line))
        {
            User = ConvertLineToRecordForUsers(Line, "#//#");
            vUsers.push_back(User);
        }
        MyFile.close();

    }

    return vUsers;
}

bool ChekAccessPermission(enPermission Permission)
{
    vector<stUsers> vUser = LoadUsersFromFile(CurrentUserFile);

    if(vUser[0].Permissions == enPermission::eAll)
        return true;
    
    if((Permission & vUser[0].Permissions ) == Permission)
        return true;
    else
        return false;    

}

void ShowEndScreen()
{
    cout << "===============================================\n";
    cout << "\t\tEnd Screen\n";
    cout << "===============================================\n";

}
stClient ChangeClientRecord(string AccountNumber)
{
    stClient Client;
    Client.AccountNumber = AccountNumber;
    cout << "\n\nEnter PinCode ?";
    getline(cin >> ws, Client.PincCode);

    cout << "Enter Name?";
    getline(cin, Client.Name);

    cout << "Enter Phone?";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance?";
    cin >> Client.Accountbalance;

    return Client;

}
enum enMainMenueOptions
{
    enListClients = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    eFindClient = 5, eLogout = 8, TransactionMenue = 6,
    eManageUsers = 7

};
bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<stClient>& vClient)
{
    for (stClient& C : vClient)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }

    }

    return false;

}
void SaveClientDataToFile(string FileName, vector <stClient> vClient)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string DateLine;

    if (MyFile.is_open())
    {
        for (stClient C : vClient)
        {

            DateLine = ConvertRecordToLine(C, "#//#");
            MyFile << DateLine << "\n";



        }
        MyFile.close();
    }


}

void ShowAllClientsScreen()
{


     if(!ChekAccessPermission(enPermission::pListClient))
     {
        PrintShow("Not You Allow Show Client !!.");
        return;
     }





    vector <stClient> vClient = LoadClientsDataFromFile(ClientFileName);
    cout << "\n\t\t\t\t\t Client List (" << vClient.size() << ") Client(s).";
    cout << "\n-----------------------------------------------------";
    cout << "---------------------------------------\n";

    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n-------------------------------------------------";
    cout << "--------------------------------------------\n";

    if (vClient.size() == 0)
        cout << "\t\t\tNo Clients Available In the System!\n";
    else

        for (stClient Client : vClient)
        {
            PrintClientRecord(Client);
            cout << endl;
        }

    cout << "-------------------------------------------------";
    cout << "--------------------------------------------\n" << endl;


}
void GoBackToMainMenue()
{
    PrintShow("\nLet's Go to Main Menu..!\n");
    cout << "\n\nPress any key to go back Main Menue...";
    system("pause>0");
    ShowMainMenue();
}
string ConvertRecordToLine(stClient Client, string Seprator = "#//#")
{
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seprator;
    stClientRecord += Client.PincCode + Seprator;
    stClientRecord += Client.Name + Seprator;
    stClientRecord += Client.Phone + Seprator;
    stClientRecord += to_string(Client.Accountbalance);

    return stClientRecord;

}
vector<stClient> DeletFromFile(const vector <stClient>& vClient)
{
    vector <stClient> vClient2;
    for (const stClient& C : vClient)
    {
        if (C.MarkForDelete == false)
        {
            vClient2.push_back(C);
        }

    }

    return vClient2;
}
void DeleteClientByAccountNumber(string AccountNumebr, vector <stClient>& vClient)
{
    stClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumebr, vClient, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want delete this clients y/n\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumebr, vClient);

            vClient = DeletFromFile(vClient);
            SaveClientDataToFile(ClientFileName, vClient);
            cout << "\n\nClient Delete Succssfluy.\n";

        }

    }


}
bool UpdateClientByAccountNumebr(string AccountNumebr, vector<stClient>& vClient)
{
    stClient Client;
    char Answer = 'y';
    if (FindClientByAccountNumber(AccountNumebr, vClient, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want Update this clients y/n\n";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            for (stClient& C : vClient)
            {
                if (AccountNumebr == C.AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumebr);
                    break;
                }


            }
            SaveClientDataToFile(ClientFileName, vClient);
            cout << "Updated Done.";
            return true;

        }


        return false;
    }

    return false;
}
string ReadClientText()
{
    string Text;
    cout << "Please Enter Text :\n";
    getline(cin, Text);

    return Text;
}
void ShowDeleteClientScreen()
{
    if(!ChekAccessPermission(enPermission::pDeleteClient))
     {
        PrintShow("Not You Allow Delete Client !!.");
        return;
     }
    cout << "=============================================\n";
    cout << "\tDelete Client Screen";
    cout << "\n=============================================\n";
    vector <stClient> vClient = LoadClientsDataFromFile(ClientFileName);
    cin.ignore();
    string AccountNumber = ReadText("Please Account Number Client Do You Delete .");
    DeleteClientByAccountNumber(AccountNumber, vClient);



}
void ShowUpdateClientScreen()
{
    if(!ChekAccessPermission(enPermission::pUpdateClient))
    {
        PrintShow("Not You Allow Update Client !!.");
        return;
    }
    cout << "\n--------------------------------------------------\n";
    cout << "\tUpdate Client Info Screen\n";
    cout << "\n--------------------------------------------------\n";

    vector<stClient> vClient = LoadClientsDataFromFile(ClientFileName);
    cin.ignore();
    string AccountNumebr = ReadText("Enter Account Numebr.");
    UpdateClientByAccountNumebr(AccountNumebr, vClient);

}
void ShowAddNewClientScreen()
{
    cout << "\n------------------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n------------------------------------------\n";

    AddNewClient();
}
void AddDataLineToFile(string FilName, string stDataLine)
{
    ofstream MyFile(FilName, ios::out | ios::app); // فتح مباشر مع append

    if (MyFile.is_open())
    {
        MyFile << stDataLine << "\n";
        MyFile.close();
    }
    else
    {
        cout << "Failed to open file!\n";
    }
}

short ReadMainMenueOption()
{
    cout << "Choos What do you want to do ? [1 to 6]?";
    short Choice = 0;
    cin >> Choice;

    return Choice;
}
void AddNewClient()
{
    stClient Client;
    Client = ReadClient();
    AddDataLineToFile(ClientFileName, ConvertRecordToLine(Client));
}
void ShowFindClientScreen()
{
     if(!ChekAccessPermission(enPermission::pFindClient))
     {
        PrintShow("Not You Allow Find Client !!.");
        return;
     }
    cout << "\n-------------------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-------------------------------------------\n";

    vector<stClient> vClient = LoadClientsDataFromFile(ClientFileName);

    stClient Client;
    cin.ignore();
    string AccountNumebr = ReadClientText();

    if (FindClientByAccountNumber(AccountNumebr, vClient, Client))
    {
        PrintClientCard(Client);

    }


}
void AddNewClients()
{
    char AddMore = 'Y';
    do
    {
        cout << "Adding New Client:\n\n";
        AddNewClient();
        cout << "\nClient Added Successfuly, do you want to add more clients? Y/N?";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');

}
short ReadPsotiveNumberFromTo(short To, short From, const string& Message)
{
    short Num = 0;
    do
    {
        cout << Message << "\n";
        cin >> Num;
    } while (Num < 0 || Num > To || Num < From);

    return Num;
}
void ShowAddNewClientsScreen()
{
    if(!ChekAccessPermission(enPermission::pAddClient))
     {
        PrintShow("Not You Allow Add Client !!.");
        return;
     }
    cout << "\n-----------------------------------------------------\n";
    cout << "\tAdd New Clients Screen";
    cout << "\n-----------------------------------------------------\n";

    AddNewClients();
}
string ReadText(string Text)
{
    cout << Text << "\n";

    getline(cin >> ws, Text);

    return Text;
}
enum enTransAction {
    Deposit = 1,
    WithDrow = 2,
    TotalBalance = 3,
    MainMenu = 4
};
void PrintShow(string Message)
{
    cout << string(20, '=') << "\n";
    cout << string(5, ' ');
    cout << Message << "\n";
    cout << string(20, '=') << "\n";
}
void DepositBalanceToClientByAccountNumber(string Account, double amount, vector<stClient>& vClient)
{
    char Answer = 'n';

    cout << "\n\nAre you sure you want perform this transaction y/n ?";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
        for (stClient& C : vClient)
        {
            if (C.AccountNumber == Account)
            {
                C.Accountbalance += amount;
                SaveClientDataToFile(ClientFileName, vClient);
                cout << "\n\nDone Successfully. New balance is: " << C.Accountbalance << "\n";

                return;
            }
        }

    }


}
void ShowDepositScreen()
{

    cout << "\n--------------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n--------------------------------------\n";

    stClient Client;

    vector<stClient> vClient = LoadClientsDataFromFile(ClientFileName);

    string AccountNumebr = ReadText("Please Enter AccountNumber");

    while (!FindClientByAccountNumber(AccountNumebr, vClient, Client))
    {
        cout << "\nClient with [" << AccountNumebr << "] does not exit.\n";
        AccountNumebr = ReadText("Please Enter Anthor amount");
    }

    PrintClientCard(Client);

    double Amount = 0;
    cout << "\nPlease enter deposit amount?";
    cin >> Amount;

    DepositBalanceToClientByAccountNumber(AccountNumebr, Amount, vClient);

}
void ShowWithDrowScreen()
{
    cout << "\n--------------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n--------------------------------------\n";

    stClient Client;

    vector<stClient> vClients = LoadClientsDataFromFile(ClientFileName);

    string AccountNumber = ReadText("Enter account Number?");

    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exit.\n";
        AccountNumber = ReadText("Enter AccountNumber Anthor");
    }

    PrintClientCard(Client);

    double Amount = 0;
    cout << "\nPlease enter With amount?";
    cin >> Amount;


    while (Amount > Client.Accountbalance)
    {
        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.Accountbalance;
        cout << "\nPlease enter anthor amount \n";
        cin >> Amount;
    }

    DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);



}
void ShowTotalBalances()
{
    vector<stClient> vClients = LoadClientsDataFromFile(ClientFileName);
    cout << "\n\t\t\t\tBalances List (" << vClients.size() << ") Clients(s).";
    cout << "\n-------------------------------------------------";
    cout << "--------------------------------------\n";

    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n-------------------------------------------------";
    cout << "--------------------------------------\n";

    double TotalBalance = 0;
    if (vClients.size() == 0)
        cout << "\t\t\tNo Clients Available In the System!";
    else
    {
        for (stClient Client : vClients)
        {
            PrintClientRecordMini(Client);
            TotalBalance += Client.Accountbalance;

            cout << endl;
        }
    }


    cout << "\n-------------------------------------------------";
    cout << "--------------------------------------\n";
    cout << "\t\t\t\t\t Total Balances = " << TotalBalance;


}
void ShowTotalBalancesScreen()
{

    ShowTotalBalances();
}
void PerfromTransActionMenueOption(enTransAction TransMenueOption)
{
    if (TransMenueOption == enTransAction::Deposit)
    {
        system("cls");
        ShowDepositScreen();
        GoBackToMainMenue();
    }
    else if (TransMenueOption == enTransAction::WithDrow)
    {
        system("cls");
        ShowWithDrowScreen();
        GoBackToMainMenue();

    }
    else if (TransMenueOption == enTransAction::TotalBalance)
    {
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToMainMenue();
    }
    else if (TransMenueOption == enTransAction::MainMenu)
        GoBackToMainMenue();
}
void MenuTransaction()
{

    if(!ChekAccessPermission(enPermission::pTransaction))
     {
        PrintShow("Not You Allow Transaction Client !!.");
        return;
     }
    cout << "===============================================================\n";
    cout << "\t\t Transaction Menue Screen\n";
    cout << "===============================================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] WithDrow.\n";
    cout << "\t[3] Total Balance .\n";
    cout << "\t[4] Main Menue.\n";
    cout << "===============================================================\n";
    PerfromTransActionMenueOption((enTransAction)ReadPsotiveNumberFromTo(4, 1, "Enter Option .?"));

}
void Login();
void ShowManageUserMenu();

void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{

    

    switch (MainMenueOption)
    {
    case enMainMenueOptions::enListClients:
    {

            system("cls");
            ShowAllClientsScreen();
            GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
    {

            system("cls");
            ShowAddNewClientsScreen();
            GoBackToMainMenue();
      
    }
    case enMainMenueOptions::eDeleteClient:
    {
            system("cls");
            ShowDeleteClientScreen();
            GoBackToMainMenue();
        
        break;
    }
    case enMainMenueOptions::eUpdateClient:
    {
        
            system("cls");
            ShowUpdateClientScreen();
            GoBackToMainMenue();
       
        break;
    }
    case enMainMenueOptions::eFindClient:
    {
        
            system("cls");
            ShowFindClientScreen();
            GoBackToMainMenue();
        
        break;
    }
    case enMainMenueOptions::TransactionMenue:
    {
        
            system("cls");
            MenuTransaction();
            GoBackToMainMenue();
        break;
      
    }
    case enMainMenueOptions::eManageUsers:
    {
       
            system("cls");
            ShowManageUserMenu();
            GoBackToMainMenue();

        break;

    }
    case enMainMenueOptions::eLogout:
    {
        system("cls");
        Login();
        break;
    }
    }

}
bool IsUserInsystem(const vector<stUsers>& vUsers, string NameUser, string& PassWord)
{
    for (const stUsers& U : vUsers)
    {
        if (U.Name == NameUser)
        {
            PassWord = U.PassWord;
            return true;
        }
    }

    return false;
}

void SaveOneUserInFile(string PathFile, const stUsers& OneUser)
{
    fstream MyFile;
    MyFile.open(PathFile, ios::out);
    if (MyFile.is_open())
    {
        MyFile << ConvertRecordToLineForUsers(OneUser);
    }

    MyFile.close();
}
stUsers SelectCurrentUser(const string& Name)
{

    vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);
    stUsers CrruentUser;
    for (const stUsers& U : vUsers)
    {
        if (Name == U.Name)
        {
            CrruentUser = U;
            break;
        }

    }

    return CrruentUser;
}
void Login()
{
    cout << "\n-----------------------------------------\n";
    cout << "\tLogin Screen\n";
    cout << "\n-----------------------------------------\n";
    vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);
    string PassWordOrg = "1234";





    string UserName = ReadText("Enter user name : ");
    string PassWord = ReadText("Enter password  : ");



    while (!IsUserInsystem(vUsers, UserName, PassWordOrg) || (PassWord != PassWordOrg))
    {

        cout << "Invlaid Username/Password!\n";
        UserName = ReadText("Enter username : ");
        PassWord = ReadText("Enter password : ");

    }


    SaveOneUserInFile(CurrentUserFile, SelectCurrentUser(UserName));
    ShowMainMenue();



}
enum enMangeOption {

    eListUsers = 1, eAddUser = 2,
    eDeleteUser = 3, eUpdateUser = 4,
    eFindUser = 5, eMainMenue = 6

};


void PrintHeaderTableUsers()
{
    cout << "\n\n\t\tList Menue Users System (s)..\n";
    cout << "\n------------------------------------";
    cout << "------------------------------\n";
    cout << "| " << left << setw(20) << "User Name";
    cout << "| " << left << setw(10) << "Password";
    cout << "| " << left << setw(3) << "Permissons";

}
void PrintOneRecordUser(const stUsers& User)
{
    cout << "| " << left << setw(20) << User.Name;
    cout << "| " << left << setw(10) << User.PassWord;
    cout << "| " << left << setw(3) << User.Permissions;
}
void ListUsers()
{
    vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);

    PrintHeaderTableUsers();
    cout << "\n";
    for (const stUsers& U : vUsers)
    {
        PrintOneRecordUser(U);
        cout << "\n";
    }

}

void ShowManageUserMenu();
void GoToManagerMenu()
{
    cout << "\n\nPress any key to go back Manage Menue...";
    system("pause>0");
    ShowManageUserMenu();

}

void PermissionsToUSer(stUsers& User)
{
    char Answer = 'n';
    cout << "Show Client ? \n";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
    {
        User.Permissions += enPermission::pListClient;
    }

    cout << "Add Client ? \n";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
    {
        User.Permissions += enPermission::pAddClient;
    }


    cout << "Delete Client ? \n";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
    {
        User.Permissions += enPermission::pDeleteClient;
    }

    cout << "Update Client ? \n";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
    {
        User.Permissions += enPermission::pUpdateClient;
    }

    cout << "Transaction Client ? \n";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
    {
        User.Permissions += enPermission::pTransaction;
    }

    cout << "Manage Client ? \n";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
    {
        User.Permissions += enPermission::pManagerClient;
    }
}
stUsers AddUser()
{
    cout << "\n-------------------------------------\n";
    cout << "\t\tAdd New User .\n";
    cout << "\n-------------------------------------\n";

    char GiveFullAccsee = 'n';
    stUsers User;

    User.Name = ReadText("Enter UserName ?");
    User.PassWord = ReadText("Enter Password ?");

    cout << "Do You want to given full access y/n?";
    cin >> GiveFullAccsee;

    if (tolower(GiveFullAccsee) != 'y')
    {
        PermissionsToUSer(User);
    }
    else
        User.Permissions = -1;



    return User;
}

string ConvertRecordToLineForUsers(const stUsers& User)
{
    string LineUser = "";

    LineUser += User.Name + "#//#";

    LineUser += User.PassWord + "#//#";

    LineUser += to_string(User.Permissions);

    return LineUser;
}
void SaveUsersToFile(string FileName, const vector <stUsers>& vUsers)
{

    fstream FileUsers;
    FileUsers.open(FileName, ios::app);
    string Line = "";
    if (FileUsers.is_open())
    {
        for (const stUsers& U : vUsers)
        {
            Line = ConvertRecordToLineForUsers(U);
            FileUsers <<endl<<Line;
        }
        
    }
    FileUsers.close();

}

void SaveUsersToFileWithDelLast(string FileName, const vector <stUsers>& vUsers)
{

    fstream FileUsers;
    FileUsers.open(FileName, ios::out);
    string Line = "";
    if (FileUsers.is_open())
    {
        for (const stUsers& U : vUsers)
        {

            Line = ConvertRecordToLineForUsers(U);
            FileUsers << Line;
            FileUsers << endl;
        }

    }
    FileUsers.close();

}
void AddMoreUsers()
{
    char AddMore = 'n';

    stUsers User;
    vector<stUsers> vUsers;
    do
    {
        User = AddUser();
        vUsers.push_back(User);
        cout << "\nAdded User Succsflly.. ! \n";

        cout << "Do you add new user ? y/n\n";
        cin >> AddMore;

    } while (AddMore == 'Y' || AddMore == 'y');

    SaveUsersToFile(UsersFileName, vUsers);

}

bool IsUserNameJustInSystem(const string& UserName, const vector<stUsers>& vUsers, stUsers& User)
{
    for (const stUsers& U : vUsers)
    {
        if (U.Name == UserName)
        {
            User = U;
            return true;
        }
    }


    return false;
}

void PrintCardUser(const stUsers& User)
{
    cout << "\n-----------[User Info]-----------\n";
    cout << "Name User :" << User.Name << "\n";
    cout << "PassWord  :" << User.PassWord << "\n";
    cout << "Perssion  :" << User.Permissions << "\n";
    cout << "-----------------------------------\n";

}

vector<stUsers> FillUserNotDelete(string UserNameForDel, const vector<stUsers>& vUser)
{
    vector<stUsers> vUserNewWithOutDeleted;
    vUserNewWithOutDeleted.reserve(vUser.size() - 1);

    for (const stUsers& U : vUser)
    {
        if (U.Name != UserNameForDel)
            vUserNewWithOutDeleted.push_back(U);

    }

    return vUserNewWithOutDeleted;

}
void DeleteOneUser()
{

    cout << "\n-----------------------------------\n";
    cout << "\t\tDelete Screen ..\n";
    cout << "\n-----------------------------------\n";
    vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);
    stUsers User;
    char SureDel = 'n';
    string NameUser = ReadText("Enter username ?");

    if (IsUserNameJustInSystem(NameUser, vUsers, User))
    {
        PrintCardUser(User);
        cout << "\n";
        cout << "Sure. Delete This User . y/n";
        cin >> SureDel;

        if (SureDel == 'y' || SureDel == 'Y')
        {
            vUsers = FillUserNotDelete(NameUser, vUsers);
            SaveUsersToFileWithDelLast(UsersFileName, vUsers);
            cout << "\n\nDelete Succssuflly..\n";
        }
        else
            cout << "does not delete user !.\n";
    }
    else
        cout << "\nNot Find User In System ..\n";




}
void DeleteMoreUser()
{
    char DeleteMore = 'n';

    do
    {
        DeleteOneUser();

        cout << "\nDo You Delete More .!..y/n";
        cin >> DeleteMore;
    } while (DeleteMore == 'Y' || DeleteMore == 'y');

}
stUsers ReadUserInfo()
{
    stUsers User;
    User.Name = ReadText("Enter Name : \n");
    User.PassWord = ReadText("Enter password ? ");
    char FullAccess = 'n';
    cout << "\nDo you add full accsess to system .!\n";
    cin >> FullAccess;

    if (toupper(FullAccess) == 'Y')
    {
        User.Permissions = -1;
    }
    else
    {
        PermissionsToUSer(User);
    }


    return User;
}
void ChekUserForUpdate(string UserName, vector<stUsers>& vUser)
{
    for (stUsers& U : vUser)
    {
        if (U.Name == UserName)
        {
            U = ReadUserInfo();
            break;
        }

    }

}
void UpdateOneUser()
{

    PrintShow("Update Screen ..");
    vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);
    stUsers User;
    char SureUpdated = 'n';
    string UserNameUpdated = ReadText("Enter User To Updated");

    if (IsUserNameJustInSystem(UserNameUpdated, vUsers, User))
    {
        PrintCardUser(User);
        cout << "\nSure.. Updateed !..\n";
        cin >> SureUpdated;
        if (SureUpdated == 'y' || SureUpdated == 'Y')
        {
            ChekUserForUpdate(UserNameUpdated, vUsers);

            SaveUsersToFileWithDelLast(UsersFileName, vUsers);
            cout << "\nUpdated Succssflly..\n";
        }
    }
    else
        cout << "\nNot Find In System..\n";
}


void FindUser()
{
    PrintShow("Find Screen . .");

    vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);

    stUsers User;
    string UserName = ReadText("Enter User Name  ?");

    if (IsUserNameJustInSystem(UserName, vUsers, User))
    {
        PrintCardUser(User);
        cout << "\nUser [" << UserName << "]. Finded Succssflly.!\n";

    }
    else
        cout << "\nUser [" << UserName << "]. Not Finded .\n";
}
void FindMoreUser()
{
    char FindMore = 'y';
    do
    {
        FindUser();
        cout << "\n\nDo you find more .! ";
        cin >> FindMore;
    } while (FindMore == 'y' || FindMore == 'Y');

}
void UpdateMoreUsers()
{
    char SureUpdatedMore = 'n';

    do
    {
        UpdateOneUser();
        cout << "\nDo you update again .. \n";
        cin >> SureUpdatedMore;
    } while (tolower(SureUpdatedMore) == 'y');

}
void PerfromManageUserMenueOption(enMangeOption OptionManageUser)
{
    switch (OptionManageUser)
    {
    case enMangeOption::eListUsers:
    {
        system("cls");
        ListUsers();
        GoToManagerMenu();
        break;
    }
    case enMangeOption::eAddUser:
    {
        system("cls");
        AddMoreUsers();
        GoToManagerMenu();
        break;
    }

    case enMangeOption::eDeleteUser:
    {
        system("cls");
        DeleteMoreUser();
        GoToManagerMenu();
        break;
    }

    case enMangeOption::eUpdateUser:
    {
        system("cls");
        UpdateMoreUsers();
        GoToManagerMenu();
        break;
    }

    case enMangeOption::eFindUser:
    {
        system("cls");
        FindMoreUser();
        GoToManagerMenu();
        break;
    }
    case enMangeOption::eMainMenue:
    {
        system("cls");
        GoBackToMainMenue();
        break;
    }
    }
}


void ShowManageUserMenu()
{
    if(!ChekAccessPermission(enPermission::pManagerClient))
     {
        PrintShow("Not You Allow Manager Client !!.");
        return;
     }
    system("cls");
    cout << "===============================================================\n";
    cout << "\t\tManage Menue Screen\n";
    cout << "===============================================================\n";
    cout << "\t[1] ListUser.\n";
    cout << "\t[2] Add New User.\n";
    cout << "\t[3] Delete User .\n";
    cout << "\t[4] Update User.\n";
    cout << "\t[5] Find User.\n";
    cout << "\t[6] Main Menu.\n";
    cout << "===============================================================\n";
    PerfromManageUserMenueOption((enMangeOption)ReadPsotiveNumberFromTo(6, 1, "Enter Option .?."));


}
void ShowMainMenue()
{
    system("cls");
    cout << "===============================================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "===============================================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client .\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Manage Users.\n";
    cout << "\t[8] Logout.\n";
    cout << "===============================================================\n";
    PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());

}

int main()
{


    Login();
    system("pause>0");



}