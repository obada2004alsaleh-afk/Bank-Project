#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsInputValidation.h"
#include"clsUsers.h"
using namespace std;


class clsDeleteClient : protected clsScreen 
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
  static void deleteClient()
{
	  if (!checkAccessRights(clsUsers::enPermissions::pDeleteClient))
	  {
		  return;
	  }
	char Check;
	_DrawScreenHeader("\t the Delete Page");
	string accountNumber;
	accountNumber = clsInputValidation::ReadVariable<string>( "enter accountNumber \n");

	while (!clsBankClient::IsClientExist(accountNumber))
	{
		accountNumber = clsInputValidation::ReadVariable<string>("the account number not found , plese enter another account number \n");
	}

	clsBankClient client = clsBankClient::Find(accountNumber);
	_printClientList(client);
	cout << "\n Are you sure delete client ?  \n";
	cin >> Check;

	if (Check == 'y' || Check == 'Y')
	{

		if (client.Delete())
		{
			cout << "client delete succefully \n";
			_printClientList(client);
		}
	}
}







};

