#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<fstream>

using namespace std;

struct StClient
{
    string Amp;
    string Opcode;
    string Name;
    string Phonon;
    double AccBal;
    bool MarkToDel = false;
};

enum enAtmOptions { eQuickWithDraw = 1, eNormalWithDraw = 2, eDeposit = 3, eCheckBalance = 4, eLogout = 5 };

const string ClientFileName = "Client.txt";
StClient CurrentClient;

void Login();
void ShowATMMainMenue();
void QuickWithDraw();
void Deposit();
void NormalWithDraw();

vector<string>SplitALLWordInString(string S1, string delim)
{
    vector<string>vStr;
    string Delim = " ";
    string sward;
    short pos = 0;

    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sward = S1.substr(0, pos);
        if (sward != " ")
        {
            vStr.push_back(sward);
        }

        S1.erase(0, pos + delim.length());
    }
    if (S1 != " ")
    {
        vStr.push_back(S1);
    }
    return vStr;
}

StClient ConvertLineToRecord(string line, string delim)
{
    StClient Client;
    vector<string>VsClient = SplitALLWordInString(line, "#//#");

    Client.Amp = VsClient[0];
    Client.Opcode = VsClient[1];
    Client.Name = VsClient[2];
    Client.Phonon = VsClient[3];
    Client.AccBal = stod(VsClient[4]);

    return Client;
}

string ConvertRecordToLine(StClient Client, string Sap = "#//#")
{
    string StClientRecord = " ";

    StClientRecord += Client.Amp + Sap;
    StClientRecord += Client.Opcode + Sap;
    StClientRecord += Client.Name + Sap;
    StClientRecord += Client.Phonon + Sap;
    StClientRecord += to_string(Client.AccBal);

    return StClientRecord;

}

vector<StClient>LoadDataFromFileToVector(string filename)
{
    vector<StClient>vClient;
    fstream MyFileName;

    MyFileName.open(filename, ios::in);

    if (MyFileName.is_open())
    {
        string line;
        StClient Client;

        while (getline(MyFileName, line))
        {
            Client = ConvertLineToRecord(line, "#//#");
            vClient.push_back(Client);
        }
        MyFileName.close();
    }
    return vClient;
}

string GetClientNoAccount()
{
    string NoAcc;
    cout << "Please Enter Your Account Number :" << endl;
    cin >> NoAcc;
    return NoAcc;
}

short ReadAtmMainMenueOption()
{
    short Op = 0;
    cout << "Chose What Do You Want To Do [ 1 to 5 ] " << endl;
    cin >> Op;
    return Op;
}

int ReadAmountMultipeOfFive()
{
    int MulFive = 0;
    do
    {
        cout << " Enter an Amount Multiple of 5 : " << endl;
        cin >> MulFive;

    } while (MulFive % 5 != 0);
    return MulFive;
}

vector<StClient>SaveClientToFileD(string Filename, vector<StClient>vClient)
{
    fstream MyFileName;
    MyFileName.open(Filename, ios::out);
    string DeleteLine;

    if (MyFileName.is_open())
    {

        for (StClient C : vClient)
        {
            if (C.MarkToDel == false)
            {
                DeleteLine = ConvertRecordToLine(C);
                MyFileName << DeleteLine << endl;

            }
        }
        MyFileName.close();


    }
    return vClient;

}

short ReadPositiveDepositAmount()
{
    short Pp = 0;

    do
    {
        cout << "Enter a Positive Deposit Amount ? " << endl;
        cin >> Pp;
    } while (Pp < 0);

    return Pp;
}

short ReadWithDrawOption()
{
    short Op = 0;
    cout << "Chose What Do You Want To Do [ 1 to 9 ] " << endl;
    cin >> Op;
    return Op;
}

void QWDAmountExceeds()
{
    cout << " the Amount Exceeds Your Balance Make Anther Choice !" << endl;
    cout << " Press Any Key To continue" << endl;
    QuickWithDraw();
}

void NWDAmountExceeds()
{
    cout << " the Amount Exceeds Your Balance Make Anther Choice !" << endl;
    cout << " Press Any Key To continue" << endl;
    NormalWithDraw();
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <StClient>& vClient)
{
    char Answer = 'n';

    cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {

        for (StClient& C : vClient)
        {
            if (C.Amp == AccountNumber)
            {
                C.AccBal += Amount;
                SaveClientToFileD(ClientFileName, vClient);
                cout << "\n\nDone Successfully. New balance is: " << C.AccBal;

                return true;
            }

        }


        return false;
    }

}

bool FindClientAccountByAccNo(StClient& Client, string AccNo, string pin)
{
    vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);

    for (StClient C : vClient)
    {
        if (C.Amp == AccNo)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

bool LoadClientInfo(string AccNo, string Pin)
{
    if (FindClientAccountByAccNo(CurrentClient, AccNo, Pin))
        return true;
    else
        return false;
}

void Deposit()
{
    cout << "____________________________________________" << endl;
    cout << "               Deposit Screen               " << endl;
    cout << "____________________________________________" << endl;
    short GetPAmount = ReadPositiveDepositAmount();
    char Answer;

    cout << " Are You Sure You Want To Perform this Transaction y/n ?" << endl;
    cin >> Answer;
    
    if (Answer == 'y' || Answer == 'Y')
    {
        CurrentClient.AccBal += GetPAmount;
        vector <StClient> vClient = LoadDataFromFileToVector(ClientFileName);
        DepositBalanceToClientByAccountNumber(CurrentClient.Amp, GetPAmount, vClient);
        cout << "Done Succsefully . New Balance is : " << CurrentClient.AccBal << endl;
        cout << "Press Any Kay To Go Back To Main Menu " << endl;
        system("pause>0");
    }
    else
    {
        Login();
    }

}

void QuickWDMenue()
{
    cout << "____________________________________________" << endl;
    cout << "               Quick WithDraw               " << endl;
    cout << "____________________________________________" << endl;
    cout << setw(15) << left << " [1] 20 " << endl;
    cout << setw(15) << left << " [2] 50" << endl;
    cout << setw(15) << left << " [3] 100 " << endl;
    cout << setw(15) << left << " [4] 200" << endl;
    cout << setw(15) << left << " [5] 400 " << endl;
    cout << setw(15) << left << " [6] 600 " << endl;
    cout << setw(15) << left << " [7] 800" << endl;
    cout << setw(15) << left << " [8] 1000 " << endl;
    cout << setw(15) << left << " [9] Exit" << endl;
}

int ReturnWithDrawOp(short WithDrawOptoin)
{
    switch (WithDrawOptoin)
    {
    case 1:
        return 20;
        break;
    case 2:
        return 50;
        break;
    case 3:
        return 100;
        break;
    case 4:
        return 200;
        break;
    case 5:
        return 600;
        break;
    case 6:
        return 800;
        break;
    case 7:
        return 800;
        break;
    case 8:
        return 1000;
        break;
    default:
        return 0;


    }
}

void QuickWithDraw()
{
    QuickWDMenue();
    cout << " Your Balance is : " << CurrentClient.AccBal << endl;
    int WithVal = ReturnWithDrawOp(ReadWithDrawOption());
    char Answer;
    cout << " Are You Sure You Want To Perform this Transaction y/n ?" << endl;
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
        if (WithVal <= CurrentClient.AccBal)
        {
            vector<StClient>vClient = LoadDataFromFileToVector(ClientFileName);
            DepositBalanceToClientByAccountNumber(CurrentClient.Amp, WithVal * -1 , vClient);
            CurrentClient.AccBal -= WithVal;
            
            cout << "Done Succsefully . New Balance is : " << CurrentClient.AccBal << endl;
            cout << "Press Any Kay To Go Back To Main Menu " << endl;
            system("pause>0");
        }
        else
        {
            NWDAmountExceeds();
        }
    }
}

void NormalWithDraw()
{
    cout << "____________________________________________" << endl;
    cout << "            NormalWithDraw Screen           " << endl;
    cout << "____________________________________________" << endl;

    char Answer;
    int MultFive = ReadAmountMultipeOfFive();
    cout << " Are You Sure You Want To Perform this Transaction y/n ?" << endl;
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
        if (MultFive <= CurrentClient.AccBal)
        {
            vector <StClient> vClients = LoadDataFromFileToVector(ClientFileName);
            DepositBalanceToClientByAccountNumber(CurrentClient.Amp, MultFive * -1, vClients);
            CurrentClient.AccBal -= MultFive;
            
            cout << "Done Succsefully . New Balance is : " << CurrentClient.AccBal << endl;
            cout << "Press Any Kay To Go Back To Main Menu " << endl;
            system("pause>0");
        }
        else
        {
            NWDAmountExceeds();
        }
    }


}

void CheckBalance()
{
    cout << "____________________________________________" << endl;
    cout << "             Check Balance Screen           " << endl;
    cout << "____________________________________________" << endl;
    cout << " Your Balance is : " << CurrentClient.AccBal << endl;
    cout << "Press Any Kay To Go Back To Main Menu " << endl;
    system("pause>0");

}

void PerformAtmMainMenue(enAtmOptions AtmMainMenueOptions)
{
    switch (AtmMainMenueOptions)
    {
    case enAtmOptions::eQuickWithDraw:
        QuickWithDraw();
        system("cls");
        Login();
        break;
    case enAtmOptions::eNormalWithDraw:
        NormalWithDraw();
        system("cls");
        Login();
        break;
    case enAtmOptions::eDeposit:
        Deposit();
        system("cls");
        Login();
        break;
    case enAtmOptions::eCheckBalance:
        CheckBalance();
        system("cls");
        Login();
        break;
    case enAtmOptions::eLogout:
        system("cls");
        Login();
        break;
    }
}

void ShowATMMainMenue()
{
    cout << "____________________________________________" << endl;
    cout << "              ShowAtmMainMenue              " << endl;
    cout << "____________________________________________" << endl;
    cout << " [1] Quick WithDraw " << endl;
    cout << " [2] Normal WithDraw " << endl;
    cout << " [3] Deposite " << endl;
    cout << " [4] Check Balances " << endl;
    cout << " [5] Logout " << endl;

    PerformAtmMainMenue(enAtmOptions(ReadAtmMainMenueOption()));

}

void Login()
{
    bool LoginFaild = false;

    string AccountNum;
    string Pin;

    do
    {
        system("cls");
        cout << "--------------------------------------------" << endl;
        cout << "                 Login Screen               " << endl;
        cout << "--------------------------------------------" << endl;

        if (LoginFaild)
        {
            cout << " Invalid Account Number/ Pin Code " << endl;
        }

        
        cout << " Enter Your Account Number ? " << endl;
        cin >> AccountNum;
        cout << " Enter Your Pin Code ? " << endl;
        cin >> Pin;

        LoginFaild = !LoadClientInfo(AccountNum, Pin);

    } while (LoginFaild);

    ShowATMMainMenue();

}

int main()
{
    Login();
    system("pause>0");
    return 0;
}
