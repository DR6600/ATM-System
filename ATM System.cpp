#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";

struct stClientInfo
{
	string AccountNumber = "";
	string Name = "";
	string Password = "";
	string PhoneNumber = "";
	double AccountBalance = 0;
};

stClientInfo CurrentClient;

enum enMainMenueOptions { eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3, eCheckBalance = 4, eLogOut = 5 };

void StartProject();
void ShowMainMenueScreen();

template<typename T>
T ReadValidatedNumber(string message)
{
	T Number;

	while (true)
	{
		cout << message;
		cin >> Number;
		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits < std::streamsize > ::max(), '\n');
			cout << "That is not a Number, Enter a Number ";
			cin >> Number;
		}
		return Number;
	}
}

double ReadPositiveNumber(string message)
{
	double number;

	do
	{
		number = ReadValidatedNumber<double>(message);

		if (number < 0)
			cout << "Number must be positive. Try again.\n";

	} while (number < 0);

	return number;
}

short ReadNumberInRange(short to, string message)
{
	short number;

	do
	{
		number = ReadValidatedNumber<short>(message);

		if (number < 1 || number > to)
			cout << "Number must be between " << 1 << " and " << to << ". Try again.\n";

	} while (number < 1 || number > to);

	return number;
}

vector<string> SplitString(string& Text, string& Delim)
{
	vector<string> vResults;
	size_t pos = 0;

	while ((pos = Text.find(Delim)) != std::string::npos)
	{
		if (pos != 0)
		{
			vResults.emplace_back(Text.substr(0, pos));
		}

		Text.erase(0, pos + Delim.length());
	}
	if (Text != "")
	{
		vResults.emplace_back(Text);
	}
	return vResults;
}

stClientInfo ConvertLineToRecordClients(string& Line, string Seperator = "|*#*|")
{
	stClientInfo Client;
	vector<string> vClientData = SplitString(Line, Seperator);

	if (vClientData.size() == 5)
	{
		Client.AccountNumber = vClientData[0];
		Client.Name = vClientData[1];
		Client.Password = vClientData[2];
		Client.PhoneNumber = vClientData[3];
		Client.AccountBalance = stod(vClientData[4]);
	}
	return Client;
}

vector <stClientInfo> LoadCleintsDataFromFile(string FileName)
{
	vector <stClientInfo> vClients;
	ifstream MyFile(FileName);

	if (MyFile)
	{
		string Line;

		while (getline(MyFile, Line))
		{
			vClients.emplace_back(ConvertLineToRecordClients(Line));
		}
		MyFile.close();
	}
	return vClients;
}

stClientInfo Withdraw(stClientInfo& Client, double& Amount)
{
	if (Client.AccountBalance >= Amount)
	{
		Client.AccountBalance -= Amount;
		cout << fixed << setprecision(2);
		cout << "\nYou have successfully withdrawn: " << Amount << endl;
		cout << "Your new balance is: " << Client.AccountBalance << endl;
	}
	else
	{
		cout << fixed << setprecision(2);
		cout << "\nInsufficient balance! You can withdraw up to: " << Client.AccountBalance << endl;
	}
	return Client;
}

stClientInfo Deposit(stClientInfo& Client, double& Amount)
{
	Client.AccountBalance += Amount;
	cout << fixed << setprecision(2);
	cout << "\nYou have successfully deposited: " << Amount << endl;
	cout << "Your new balance is: " << Client.AccountBalance << endl;
	return Client;
}

void ShowQuickWithdrawScreen()
{
	cout << "===========================================\n";
	cout << "\t\tQuick Withdraw Screen\n";
	cout << "===========================================\n\n";
	cout << "1. Withdraw 100\n";
	cout << "2. Withdraw 200\n";
	cout << "3. Withdraw 500\n";
	cout << "4. Withdraw 1000\n";
	cout << "5. Exit\n";

	cout << fixed << setprecision(2);
	cout << "\nYou can withdraw up to: " << CurrentClient.AccountBalance << endl;

	short Option = ReadNumberInRange(5, "\nSelect an option (1-5): ");

	if (Option == 5)
	{
		return;
	}
	double Amounts[] = { 100, 200, 500, 1000 };
	Withdraw(CurrentClient, Amounts[Option - 1]);

	cout << "\nDo you want to perform another quick withdraw? (Y/N): ";
	char choice;
	cin >> choice;

	if (toupper(choice) == 'Y') ShowQuickWithdrawScreen();
}

void ShowNormalWithdrawScreen()
{
	cout << "===========================================\n";
	cout << "\t\tNormal Withdraw Screen\n";
	cout << "===========================================\n\n";

	double Amount = ReadPositiveNumber("\nEnter the amount you want to withdraw (must be a multiple of 5): ");

	while (static_cast<int>(Amount) % 5 != 0)
	{
		Amount = ReadPositiveNumber("\nAmount must be a multiple of 5. Please enter again: ");
	}

	CurrentClient = Withdraw(CurrentClient, Amount);
}

void ShowDepositScreen()
{
	cout << "===========================================\n";
	cout << "\t\tDeposit Screen\n";
	cout << "===========================================\n\n";

	double Amount = ReadPositiveNumber("\nEnter the amount you want to deposit: ");
	CurrentClient = Deposit(CurrentClient, Amount);
}

void ShowCheckBalanceScreen()
{
	cout << "===========================================\n";
	cout << "\t\tCheck Balance Screen\n";
	cout << "===========================================\n\n";
	cout << fixed << setprecision(2);
	cout << "Your current balance is: " << CurrentClient.AccountBalance << endl;
}

void GoBackToMainMenueMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenueScreen();
}

void PerformMainMenueOption(enMainMenueOptions Option)
{
	switch (Option)
	{
	case eQuickWithdraw:
		system("cls");
		ShowQuickWithdrawScreen();
		GoBackToMainMenueMenue();
		break;
	case eNormalWithdraw:
		system("cls");
		ShowNormalWithdrawScreen();
		GoBackToMainMenueMenue();
		break;
	case eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToMainMenueMenue();
		break;
	case eCheckBalance:
		system("cls");
		ShowCheckBalanceScreen();
		GoBackToMainMenueMenue();
		break;
	case eLogOut:
		StartProject();
	}
}

void ShowMainMenueScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n\n";
	cout << "1. Quick Withdraw\n";
	cout << "2. Normal Withdraw\n";
	cout << "3. Deposit\n";
	cout << "4. Check Balance\n";
	cout << "5. Log Out\n";

	PerformMainMenueOption((enMainMenueOptions)ReadNumberInRange(5, "\nSelect an option (1-5): "));
}

stClientInfo FillClientInfo(vector <stClientInfo>& vClient, string& AccountNumber)
{
	for (stClientInfo Client : vClient)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			return Client;
		}
	}
}

bool CheckClientAccuontNumberAndPassword(vector <stClientInfo>& vClient, string& AccountNumber, string& Password)
{
	for (stClientInfo C : vClient)
	{
		if (C.AccountNumber == AccountNumber && C.Password == Password)
		{
			return true;
		}
	}
	return false;
}

stClientInfo LogInClient()
{
	bool IsFirstTime = true;
	string AccountNumber = "";
	string Password = "";
	vector <stClientInfo> vClient = LoadCleintsDataFromFile(ClientsFileName);

	do
	{
		system("cls");
		cout << "===========================================\n";
		cout << "\t\tLog In Screen\n";
		cout << "===========================================\n\n";

		if (!IsFirstTime)
		{
			cout << "AccountNumber or Password is not correct! Try again.";
		}

		cout << "\n\nEnter AccountNumber? ";
		getline(cin >> ws, AccountNumber);

		cout << "\n\nEnter Password? ";
		getline(cin >> ws, Password);

		IsFirstTime = false;

	} while (CheckClientAccuontNumberAndPassword(vClient, AccountNumber, Password) == false);

	return FillClientInfo(vClient, AccountNumber);
}

void StartProject()
{
	CurrentClient = LogInClient();

	ShowMainMenueScreen();
}

int main()
{
	StartProject();

	system("pause>0");
	return 0;
}