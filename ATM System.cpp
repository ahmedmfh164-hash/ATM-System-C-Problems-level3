#include<string>
#include<vector>
#include <iostream>
#include<iomanip>
#include <fstream>
using namespace std;

const string ClientsFileName = "Bank Clients.txt";

enum enATMMainMenue {
    eQuickWthdraw=1,  eNormalWthdraw = 2, eDeposit = 3,
    eCheckBalances = 4,eLogout=5
};

enum enQuickWithdraw {
    eFirstChoice = 1, eSecondChoice = 2, eThirdChoice = 3, eForthChoice = 4,
    eFifthChoice = 5, eSixthChoice = 6, eSevenChoice = 7, eEightChoice = 8, eExit = 9
};

struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0;
    bool MarkForDelete = false;

};

void PerformATMMainMenueOption(vector<stClient>& vClient, stClient &Client);
void GoBackToATMMainMenue(vector<stClient>& vClient, stClient& Client);


vector<string> SplitString(string S1, string delim)
{
    vector<string>vString;

    size_t pos = 0;
    string sword;//define a string variable

    //use find() function to get the position of the delimiters
    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sword = S1.substr(0, pos);//store the word
        if (sword != "")
        {
            vString.push_back(sword);
        }
        S1.erase(0, pos + delim.length());//erase() until position and move to next word

    }
    if (S1 != "")
    {
        vString.push_back(S1);//it print last word of the string
    }

    return vString;
}

stClient ConvertLineToRecord(string Line, string sperator = "#//#")
{
    stClient Client;
    vector<string>vString;

    vString = SplitString(Line, sperator);

    if (vString.size() < 5)
        return Client;

    Client.AccountNumber = vString[0];
    Client.PinCode = vString[1];
    Client.Name = vString[2];
    Client.Phone = vString[3];
    Client.AccountBalance = stod(vString[4]);//cast string to double

    return Client;

}

vector<stClient> LoadClientsDataFromFile(string FileName)
{
    vector<stClient>vClient;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClient.push_back(Client);
        }

        MyFile.close();

    }

    return vClient;
}

string ConvertRecordToLine(stClient Client, string sperator = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + sperator;
    stClientRecord += Client.PinCode + sperator;
    stClientRecord += Client.Name + sperator;
    stClientRecord += Client.Phone + sperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;

}

void AddClientToFile(string FileName, string DataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {

        MyFile << DataLine << endl;

        MyFile.close();
    }

}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
    vector<stClient>vClient;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClient.push_back(Client);
        }

        MyFile.close();

    }

    return false;
}

vector<stClient>SaveClientDataToFile(string FileName, vector<stClient>& vClient)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);//overWrite

    string DataLine;

    if (MyFile.is_open())
    {
        for (stClient C : vClient)
        {
            if (C.MarkForDelete == false) {
                //we only write records that are not marked for delete

                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClient;
}

bool Deposit(string AccountNumber, vector<stClient>& vClient, stClient &Client)
{
    char Answer = 'Y';

        cout << "\n\nPlease enter deposit amount ? ";
        cin >> Client.AccountBalance;

        cout << "\n\nAre you sure you want to perform this transaction ? y/n ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            for (stClient& C : vClient)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C.AccountBalance += Client.AccountBalance;
                    Client.AccountBalance = C.AccountBalance;
                    break;
                }
            }

            SaveClientDataToFile(ClientsFileName, vClient);
            vClient = LoadClientsDataFromFile(ClientsFileName);

            cout << "New Balance is : " << fixed << setprecision(0) << Client.AccountBalance << endl;

            return true;
        }
        else
            return false;
    

    return false;
}

void ShowDepositScreen(vector<stClient>& vClient, stClient& Client)
{
    cout << "==============================================================================\n";
    cout << "\n\t\t\t\t Deposit Screen\n\n";
    cout << "==============================================================================\n";

    cout << "Your Balance is : " << fixed << setprecision(0) << Client.AccountBalance << endl;

    Deposit(Client.AccountNumber, vClient,Client);


}

stClient ReadClientAccountNumberAndPinCode()
{
    stClient Client;
    cout << "\nEnter Account Number ? ";
    cin >> Client.AccountNumber;
    cout << "\nEnter Pin Code ? ";
    cin >>Client. PinCode;
    return Client;
}

bool FindUserByAccountNumberAndPinCode(string AccountNumber, string PinCode, stClient& Client)
{
    vector<stClient>vClient = LoadClientsDataFromFile(ClientsFileName);
    for (const stClient C : vClient)
    {
        if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

void WithdrawFixedAmount(int Amount,vector<stClient>&vClient, stClient& Client)
{
    char Answer = 'Y';

    while (Amount > Client.AccountBalance)
    {
        cout << "\nAmount exceeds balance, you can withdraw up to: "
            << Client.AccountBalance;
        cout << "\nPlease enter another amount ? ";
        cin >> Amount;
    }

    cout << "\nAre you sure want perform this transaction ? y/n ? ";
    cin >> Answer;
    if (Answer == 'Y' || Answer == 'y')
    {
        for(stClient& C:vClient)
        {
            if(Client.AccountNumber==C.AccountNumber)
            {
                C.AccountBalance -= Amount;
                Client.AccountBalance = C.AccountBalance;
                break;
            }
        }
        SaveClientDataToFile(ClientsFileName,vClient);
        vClient = LoadClientsDataFromFile(ClientsFileName);
        cout << "\nDone Successfully. \nNew Balance is : " <<fixed<<setprecision(0)<< Client.AccountBalance << endl;

    }

}

void PerformQuickWithdrawMenue(vector<stClient>& vClient,stClient& Client)
{
    int Choice;

    cout << "\nChoose what do you want to do ? [1 to 9] ?   ";
    cin >> Choice;

    switch (Choice)
    {

    case enQuickWithdraw::eFirstChoice:

        WithdrawFixedAmount(50, vClient,Client);
        break;

    case enQuickWithdraw::eSecondChoice:
        WithdrawFixedAmount(100, vClient, Client);
        break;

    case enQuickWithdraw::eThirdChoice:
        WithdrawFixedAmount(200, vClient, Client);
        break;

    case enQuickWithdraw::eForthChoice:
        WithdrawFixedAmount(400, vClient, Client);
        break;

    case enQuickWithdraw::eFifthChoice:
        WithdrawFixedAmount(500, vClient, Client);
        break;

    case enQuickWithdraw::eSixthChoice:
        WithdrawFixedAmount(600, vClient, Client);
        break;

    case enQuickWithdraw::eSevenChoice:
        WithdrawFixedAmount(800, vClient, Client);
        break;

    case enQuickWithdraw::eEightChoice:
        WithdrawFixedAmount(1000, vClient, Client);
        break;

    case enQuickWithdraw::eExit:
        GoBackToATMMainMenue(vClient,Client);
        break;
    }

    
}

void ShowQuickWithdraw(vector<stClient>&vClient, stClient& Client)
{
    cout << "=======================================================\n";
    cout << "\t\t    Withdraw Screen\n";
    cout << "=======================================================\n";
    cout << "  [1] 50 \t\t\t[2] 100\n";
    cout << "  [3] 200\t\t\t[4] 400\n";
    cout << "  [5] 500\t\t\t[6] 600\n";
    cout << "  [7] 800\t\t\t[8] 1000\n";
    cout << "  [9] Exit\n";
    cout << "=======================================================\n";
    cout << "Your Balance is : " << fixed << setprecision(0)<< Client.AccountBalance<<endl;
    PerformQuickWithdrawMenue(vClient,Client);
}

bool NormalWithdraw(string AccountNumber, vector<stClient>& vClient, stClient &Client)
{
   
    char Answer = 'Y';

    cout << "\n\nPlease enter withdraw amount ? ";
    cin >> Client.AccountBalance;

    cout << "\n\nAre you sure you want to perform this transaction ? y/n ? ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        for (stClient& C : vClient)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance -=Client.AccountBalance;
                Client.AccountBalance = C.AccountBalance;
                break;
            }
        }

        SaveClientDataToFile(ClientsFileName, vClient);
        vClient = LoadClientsDataFromFile(ClientsFileName);

        cout << "New Balance is : " << fixed << setprecision(0) << Client.AccountBalance << endl;

        return true;
    }
    else
        return false;


    return false;
}
void ShowNormalWithdrawScreen(vector<stClient>& vClient, stClient& Client)
{
    cout << "==============================================================================\n";
    cout << "\t\t\t\t Withdraw Screen\n";
    cout << "==============================================================================\n";

    cout << "Your Balance is : " << fixed << setprecision(0) << Client.AccountBalance << endl;

    NormalWithdraw(Client.AccountNumber, vClient,Client);

}

bool LoadClientInfo(string AccountNumber, string  PinCode, stClient &Client)
{
    if (FindUserByAccountNumberAndPinCode(AccountNumber, PinCode, Client))
        return true;
    else
        return false;

}

void PrintBalanceRecord(stClient &Client)
{
    cout<<fixed<< Client.AccountBalance;
}

void ShowYourBalances(stClient& Client)
{

    cout << "\n========================================================";
    cout << "\n\n\t\t\tYour Balances \n\n";
    cout << "========================================================\n";
    cout << "\tBalances : " << fixed<<setprecision(0)<< Client.AccountBalance;
    cout << "\n========================================================\n";

    cout << "\n";

}

void ShowATMMainMenueScreen(vector<stClient> &vClient,stClient &Client)
{
    cout << "================================================================\n";
    cout << "\n\t\tATM Main Menue Screen\n\n";
    cout << "================================================================\n\n";
    cout << "\t\t[1] Quick Withdraw.\n";
    cout << "\t\t[2] Normal Withdraw.\n";
    cout << "\t\t[3] Deposit.\n";
    cout << "\t\t[4] Check Balances.\n";
    cout << "\t\t[5] Logout.\n";
    cout << "\n================================================================\n\n";
   
   
    PerformATMMainMenueOption(vClient,Client);

}

void Login(stClient& Client)
{
    bool LoginFailed = false;
  
    do
    {
        system("cls");

        cout << "\n==============================================================\n";
        cout << "\n\t\t   Login Screen\n";
        cout << "\n==============================================================\n";

        if (LoginFailed)
        {
            cout << "\nInvalid Account Number/ Pin Code!\n";
        }
        Client = ReadClientAccountNumberAndPinCode();

        LoginFailed = !LoadClientInfo(Client.AccountNumber,Client. PinCode, Client);
    } while (LoginFailed);

  
    system("cls");
    vector<stClient> vClient = LoadClientsDataFromFile(ClientsFileName);
    ShowATMMainMenueScreen(vClient, Client);
}

void PerformATMMainMenueOption(vector<stClient>& vClient, stClient &Client)
{
   
    int Choice;

    cout << "\nChoose what do you want to do ? [1 to 5] ?   ";
    cin >> Choice;

    switch (Choice)
    {

    case enATMMainMenue::eQuickWthdraw:
        system("cls");
        ShowQuickWithdraw(vClient,Client);
        GoBackToATMMainMenue(vClient,Client);
        break;

    case enATMMainMenue::eNormalWthdraw:
        system("cls");
        ShowNormalWithdrawScreen(vClient,Client);
        GoBackToATMMainMenue(vClient,Client);
        break;

    case enATMMainMenue::eDeposit:
        system("cls");
        ShowDepositScreen(vClient, Client);
        GoBackToATMMainMenue(vClient,Client);
        break;

    case enATMMainMenue::eCheckBalances:
        system("cls");
        ShowYourBalances(Client);
        GoBackToATMMainMenue(vClient,Client);
        break;

    case enATMMainMenue::eLogout:
        system("cls");
        Login(Client);
   

    }
}

void GoBackToATMMainMenue(vector<stClient>& vClient,stClient &Client)
{

    cout << "\n\nPress any Key go back to ATM Main menue ...";
    system("pause>0");
    system("cls");
    ShowATMMainMenueScreen(vClient,Client);

}

int main()
{
        stClient  Client;
    Login(Client);

    system("pause>0");
}

