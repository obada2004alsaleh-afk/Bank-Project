#pragma once
#include<iostream>
#include<iomanip>
using namespace std;
#include "clsBankClient.h"
#include "clsUsers.h"



class clsClientListScreen:protected clsScreen 
{

	static void _printClientRecordLine(clsBankClient client)
	{
		cout << "| " << left << setw(15) << client.AccountNumber();
		cout << "| " << left << setw(20) << client.fullName();
		cout << "| " << left << setw(12) << client.Phone;
		cout << "| " << left << setw(20) << client.email;
		cout << "| " << left << setw(13) << client.pinCode;
		cout << "| " << left << setw(11) << client.accountBalance;
	}

public:

	static void showClientList()
	{
		if (!checkAccessRights(clsUsers::enPermissions::pListClient))
		{
			return;
		}
		vector<clsBankClient>vClient;
		vClient = clsBankClient::GetClientList();
		
		string title = "\t client List Screen";
		string subTitle = "\t (" + to_string(vClient.size()) + ") Cleint \n";
		_DrawScreenHeader(title, subTitle);
		
		cout << "_____________________________________________________________________________________________________\n\n";
		cout << "| " << left << setw(15) << "AccountNumber ";
		cout << "| " << left << setw(20) << "client Name  ";
		cout << "| " << left << setw(12) << "Phone   ";
		cout << "| " << left << setw(20) << "email  ";
		cout << "| " << left << setw(13) << "pin code ";
		cout << "| " << left << setw(11) << "Account Balance ";
		cout << "\n_____________________________________________________________________________________________________\n\n";


		if (vClient.size() == 0)
		{
			cout << "\t\t\tnot found a data int the file \n";
		}
		else
		{
			for (clsBankClient client : vClient)
			{
				_printClientRecordLine(client);
				cout << endl;
			}
		}







 }

};

