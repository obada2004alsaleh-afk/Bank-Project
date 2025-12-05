#pragma once
#include<iostream>
#include<iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"
using namespace std;

class clsTotalBalance:protected clsScreen
{

	static void _printClientRecordLine(clsBankClient client)
	{
		cout << "| " << left << setw(15) << client.AccountNumber();
		cout << "| " << left << setw(20) << client.fullName();
		cout << "| " << left << setw(11) << client.accountBalance;
	}



public:

 static	void showTotalBalances() 
{
	
	vector<clsBankClient> vClient;
	vClient = clsBankClient::GetClientList();
	string sunTitle = "\t   (" + to_string(vClient.size()) + ")\t";
	_DrawScreenHeader("\tTotal Balance screen",sunTitle);
	
	float totalBalances = 0;

	cout << "\n\t\t\t\t\t client list (" << vClient.size() << ") client(s). \t\t\t\n";
	cout << "_____________________________________________________________________________________________________\n\n";
	cout << "| " << left << setw(15) << "AccountNumber ";
	cout << "| " << left << setw(20) << "Client Name   ";
	cout << "| " << left << setw(11) << "Account Balance ";
	cout << "\n_____________________________________________________________________________________________________\n\n";

	float totalBalance = clsBankClient::GettotalBalances();

	if (vClient.size() == 0)
	{
		cout << "\t\t\tnot found a data in the file \n";
	}
	else
	{
		for (clsBankClient client : vClient)
		{
			_printClientRecordLine(client);
			cout << endl;
		}
	}

	cout << "\n_____________________________________________________________________________________________________\n\n";
	cout << "\n_____________________________________________________________________________________________________\n\n";

	cout << "\t\t total balance = " << totalBalance << endl;
	cout << "( " << clsString::NumberToText(totalBalance) << " )" << endl;
}








};

