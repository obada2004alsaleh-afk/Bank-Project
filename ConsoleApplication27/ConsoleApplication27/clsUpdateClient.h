#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsInputValidation.h"

using namespace std;

class clsUpdateClient:protected clsScreen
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

	static void _readclientinfo(clsBankClient& client)
	{
		cout << "first name ? : ";
		client.FirstName = clsInputValidation::ReadVariable<string>();
		cout << "\nlast name ? : ";
		client.lastName = clsInputValidation::ReadVariable<string>();

		cout << "\nemail ? : ";
		client.email = clsInputValidation::ReadVariable<string>();

		cout << "\nenter phone ? : ";
		client.Phone = clsInputValidation::ReadVariable<string>();

		cout << "\npin code ? : ";
		client.pinCode = clsInputValidation::ReadVariable<string>();

		cout << "\n balance ? : ";
		client.accountBalance = clsInputValidation::ReadVariable<double>();

	}
public:
	static void updateClient()
{
		if (!checkAccessRights(clsUsers::enPermissions::pUpdateClient))
		{
			return;
		}

		_DrawScreenHeader("\t The update page");
	string accountNumber;
	accountNumber = clsInputValidation::ReadVariable<string>();("\n\nplese enter clint account number : ");
	while (! clsBankClient::IsClientExist(accountNumber))
	{
		accountNumber = clsInputValidation::ReadVariable<string>("account number is not found , chose another one : ");

	}
     clsBankClient client =  clsBankClient::Find(accountNumber);
	 _printClientList(client);
	 char check;
	 cout << "update client \n";
	 cout << "\n___________________\n";
	 cout << "are you sure to Update client \n";
	 cin >> check;
	 if (check == 'y' || check == 'Y')
	 {
		 _readclientinfo(client);

		 clsBankClient::enSaveResults SaveResult;

		 SaveResult = client.Save();

		 switch (SaveResult)
		 {
		 case clsBankClient::enSaveResults::svSecceded:
			 cout << "\naccount updated succecfully\n";
			 _printClientList(client);
			 break;

		 case clsBankClient::enSaveResults::svFaildEmptyObject:
			 cout << "error account was not saved\n";
			 break;

		 }
	 }
}


};

