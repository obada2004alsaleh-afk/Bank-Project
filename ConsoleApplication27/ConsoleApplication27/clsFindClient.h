#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"

using namespace std;

class clsFindClient : protected clsScreen
{

	static void _printClientList(clsBankClient client)
	{
		cout << "Client Card: \n";
		cout << "_________________\n";
		cout << "FirstName : " << client.FirstName << endl;
		cout << "LastName : " << client.lastName << endl;
		cout << "FullName : " << client.fullName() << endl;
		cout << "Email : " << client.email << endl;
		cout << "Phone : " << client.Phone << endl;
		cout << "Acc.Number : " << client.AccountNumber() << endl;
		cout << "Pin Code : " << client.pinCode << endl;
		cout << "Acc.Balance : " << client.accountBalance << endl;

	}


public:
	static void ShowFindClient()
	{
		if (!checkAccessRights(clsUsers::enPermissions::pFindClient))
		{
			return;
		}
		_DrawScreenHeader("\t Find Cleint Screen");
		string accountNumber = clsInputValidation::ReadVariable<string>("plese enter account number\n");
		while (!clsBankClient::IsClientExist(accountNumber))
		{
			string accountNumber = clsInputValidation::ReadVariable<string>("The Account number Is Not Fount , enter another number\n");
		}
	
		clsBankClient client = clsBankClient::Find(accountNumber);

		
			_printClientList(client);
	}



};

