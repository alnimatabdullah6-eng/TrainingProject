#include <iostream>
#include<vector>
#include<string>
#include <fstream>
#include <iomanip>
using namespace std;
void ShowTransacyionsMenu();
void ShowMainMenue();
const string ClientsFileName = "C:\\myFiles\\Clients.txt";
enum enMainMenueOptions
{
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eShowTransectionsMenue = 6, eCopyClient = 7, eExit = 8
};
enum enenTransectionMenurOptions {
	eDeposit = 1, eWithDraw = 2, eShowTotalBalance = 3, eShowMainMenue = 4
};
struct stClient {
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
vector<string> SplitString(string s1, string delim) {
	vector<string>vString;
	short pos = 0;
	string word = "";
	while ((pos = s1.find(delim)) != std::string::npos) {
		word = s1.substr(0, pos);
		if (word != "") {
			vString.push_back(word);
		}
		s1.erase(0, pos + delim.length());
	}
	if (s1 != "")
		vString.push_back(s1);
	return vString;
}
stClient ConvertLinetoRecord(string Line, string Seperator =
	"#//#")
{
	stClient Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Seperator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);
	return Client;
}
vector <stClient> LoadCleintsDataFromFile(string FileName)
{
	vector <stClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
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
string readAccountNumber() {
	string AccountNumber;
	cout << "enter account number : ";
	cin >> AccountNumber;
	return AccountNumber;
}
bool FindClientByAccountNumber(string AccountNumber, vector <stClient>& vClients, stClient&
	Client)
{

	for (stClient C : vClients)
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
	cout << "\nThe following are the client details:\n";
	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code : " << Client.PinCode;
	cout << "\nName : " << Client.Name;
	cout << "\nPhone : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
}
void PrintClientRecord(stClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void Print3ClientRecord(stClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintAllClientsData(vector <stClient> vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")  Client(s).";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	for (stClient Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}
stClient ReadNewClient() {
	stClient client;
	cout << "enter account number : ";
	getline(cin >> ws, client.AccountNumber);
	cout << "enter Pine Code : ";
	getline(cin, client.PinCode);
	cout << "enter name : ";
	getline(cin, client.Name);
	cout << "enter phone : ";
	getline(cin, client.Phone);
	cout << "enter account balanc : ";
	cin >> client.AccountBalance;
	return client;


}
string comvertRecordToLine(stClient client, string seperator = "#//#") {
	string s1 = "";
	s1 = client.AccountNumber + seperator + client.PinCode + seperator + client.Name + seperator + client.Phone + seperator + to_string(client.AccountBalance);
	return s1;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void addNewClient() {
	stClient client;
	client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, comvertRecordToLine(client));
}

void addClients() {
	char AddMore = 'Y';
	do {
		system("cls");
		cout << "Adding New Client:\n\n";
		addNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}

bool MarkClientForDeleteByAccountNumber(string accountNumber, vector<stClient>& vClient) {
	for (stClient& C : vClient) {
		if (C.AccountNumber == accountNumber) {
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

vector <stClient> SaveCleintsDataToFile(string FileName, vector
	<stClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	string DataLine;
	if (MyFile.is_open())
	{
		for (stClient C : vClients) {
			if (C.MarkForDelete == false) {
				DataLine = comvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;

}

bool DeleteClientByAccountNumber(string AccountNumber, vector
	<stClient>& vClients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);
			vClients = LoadCleintsDataFromFile(ClientsFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}

	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}

stClient updatClient(stClient client) {
	cout << "enter pinCode : ";
	cin >> client.PinCode;
	cout << "\n enter name : ";
	getline(cin >> ws, client.Name);
	cout << "\n enter phone : ";
	cin >> client.Phone;
	cout << "\n enter AccountBalance : ";
	cin >> client.AccountBalance;
	return client;
}
bool updateClientByAccountNumber(string AccountNumber, vector
	<stClient>& vClients)
{
	stClient Client;

	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want update this client? y/n ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			for (stClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = updatClient(Client);
					break;
				}
			}
			SaveCleintsDataToFile(ClientsFileName, vClients);


			cout << "\n\nClient Update Successfully.";
			return true;
		}

	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}

void ShowDeleteClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";
	vector <stClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = readAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}
void ShowUpdateClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";
	vector <stClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = readAccountNumber();
	updateClientByAccountNumber(AccountNumber, vClients);
}
void ShowAddNewClientsScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";
	addClients();
}
void ShowFindClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";
	vector <stClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	stClient Client;
	string AccountNumber = readAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
		PrintClientCard(Client);
	else
		cout << "\nClient with Account Number[" << AccountNumber
		<< "] is not found!";
}

stClient FindClient()
{

	vector <stClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	stClient Client;
	string AccountNumber = readAccountNumber();
	FindClientByAccountNumber(AccountNumber, vClients, Client);
	return Client;
}


void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}
void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}
void GoBackShowTransacyionsMenu() {
	cout << "\n press any key to go back to transaction menue .... \n";
	system("pause>0");
	ShowTransacyionsMenu();
}

short ReadMainMenueOption()
{
	cout << "Choose what do you want to do? [1 to 6]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}
short ReadTransactionMenueOption()
{
	cout << "Choose what do you want to do? [1 to 4]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}
void deposetBalance(string accountNumber, int amount, vector<stClient>& vClient) {
	char answer = 'n';
	cout << "\n are you sure you want perform this transaction ? y/n ? ";
	cin >> answer;
	if (answer == 'y' || answer == 'Y') {
		for (stClient& C : vClient) {
			if (C.AccountNumber == accountNumber) {
				C.AccountBalance += amount;
				SaveCleintsDataToFile(ClientsFileName, vClient);
				cout << "\n done successfully. New balance is: " << C.AccountBalance;
			}
		}
	}
}
void WithDrawBalance(string accountNumber, int amount, vector<stClient>& vClient) {
	char answer = 'n';
	cout << "\n are you sure you want perform this transaction ? y/n ? ";
	cin >> answer;
	if (answer == 'y' || answer == 'Y') {
		for (stClient& C : vClient) {
			if (C.AccountNumber == accountNumber) {
				if (C.AccountBalance >= amount) {
					C.AccountBalance -= amount;
					SaveCleintsDataToFile(ClientsFileName, vClient);
					cout << "\n done successfully. New balance is: " << C.AccountBalance;
				}

				else
					cout << "sorry, amount>C.AccountBalance you can withdraw : " << C.AccountBalance;
			}
		}
	}
}

void CopyClient() {
	stClient client;
	client = FindClient();
	AddDataLineToFile(ClientsFileName, comvertRecordToLine(client));
}
void ShowDepositscreen() {
	cout << "\n ------------------------------------\n";
	cout << " \tDeposit Secreen \n";
	cout << "     ------------------------------------\n";
	stClient client;
	vector<stClient>vClient = LoadCleintsDataFromFile(ClientsFileName);
	string accountNumber = readAccountNumber();
	while (!FindClientByAccountNumber(accountNumber, vClient, client)) {
		cout << "\n client with[" << accountNumber << " ] does nit exist .\n";
		accountNumber = readAccountNumber();
	}
	PrintClientCard(client);
	int amount = 0;
	cout << "please enter deposit amount \n";
	cin >> amount;
	deposetBalance(accountNumber, amount, vClient);
}
void ShowWithDrawscreen() {
	cout << "\n ------------------------------------\n";
	cout << " \tWith Draw Secreen \n";
	cout << "     ------------------------------------\n";
	stClient client;
	vector<stClient>vClient = LoadCleintsDataFromFile(ClientsFileName);
	string accountNumber = readAccountNumber();
	while (!FindClientByAccountNumber(accountNumber, vClient, client)) {
		cout << "\n client with[" << accountNumber << " ] does nit exist .\n";
		accountNumber = readAccountNumber();
	}
	PrintClientCard(client);
	int amount = 0;
	cout << "please enter deposit amount \n";
	cin >> amount;
	WithDrawBalance(accountNumber, amount, vClient);
}
void totalBalance() {
	vector <stClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	cout << "\n\t\t\t\t\t balance list (" << vClients.size() << " ) Client(s).";
	cout << "\n----------------------------------------------------------------------------------------------------------------\n";
	cout << "| " << left << setw(15) << "Account Number ";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance\n";

	double totalBalanc = 0;
	if (vClients.size() == 0) {
		cout << "\t\t\t\t No Client Available In the System !";
	}
	else {
		for (stClient c : vClients) {
			Print3ClientRecord(c);
			totalBalanc += c.AccountBalance;
			cout << endl;

		}
		cout << "\n----------------------------------------------------------------------------------------------------------------\n";
		cout << "\t\t\t total balance = " << totalBalanc;
	}


}
void PerfromTransactionMenueOption(enenTransectionMenurOptions TransectionMenurOptions) {
	vector <stClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	switch (TransectionMenurOptions) {
	case enenTransectionMenurOptions::eDeposit: {
		system("cls");
		ShowDepositscreen();
		GoBackShowTransacyionsMenu();
		break;
	}
	case enenTransectionMenurOptions::eWithDraw: {
		system("cls");
		ShowWithDrawscreen();
		GoBackShowTransacyionsMenu();
		break;
	}
	case enenTransectionMenurOptions::eShowTotalBalance: {
		system("cls");
		totalBalance();
		GoBackShowTransacyionsMenu();
		break;
	}
	case enenTransectionMenurOptions::eShowMainMenue: {
		system("cls");
		GoBackToMainMenue();

		break;
	}

	}
}
void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
	vector <stClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	switch (MainMenueOption)
	{
	case enMainMenueOptions::eListClients:
	{
		system("cls");
		PrintAllClientsData(vClients);
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eAddNewClient:
		system("cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eDeleteClient:
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eUpdateClient:
		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eFindClient:
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eShowTransectionsMenue:
		system("cls");
		ShowTransacyionsMenu();
		break;
	case enMainMenueOptions::eCopyClient:
		system("cls");
		CopyClient();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eExit:
		system("cls");
		ShowEndScreen();
		break;
	}
}

void ShowTransacyionsMenu() {
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Transection Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] WithDraw.\n";
	cout << "\t[3] ShowTotalBalance.\n";
	cout << "\t[4] ShowMainMenue.\n";
	cout << "===========================================\n";
	PerfromTransactionMenueOption((enenTransectionMenurOptions)ReadTransactionMenueOption());
}


void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Copy Client.\n";
	cout << "\t[8] Exit.\n";
	cout << "===========================================\n";
	PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}
int main()
{
	ShowMainMenue();
	system("pause>0");
	return 0;
}
