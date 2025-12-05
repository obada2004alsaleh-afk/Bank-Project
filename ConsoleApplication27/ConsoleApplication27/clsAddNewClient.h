#pragma once
#include <iostream>
using namespace std;
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "clsUsers.h"


class clsAddNewClient:protected clsScreen
{
	static void _printClientList(clsBankClient client)
	{
		cout << "Client Card: \n";
		cout << "_________________\n";
		cout << "FirstName : " << client.FirstName<<endl;
		cout << "LastName : " << client.lastName<<endl;
		cout << "FullName : " << client.fullName()<<endl;
		cout << "Email : " << client.email<<endl;
		cout << "Phone : " << client.Phone<<endl;
		cout << "Acc.Number : " << client.AccountNumber()<<endl;
		cout << "Pin Code : " << client.pinCode<<endl;
		cout << "Acc.Balance : " << client.accountBalance<<endl;

	}
	static void _readclientinfo(clsBankClient & client)
		{
			client.FirstName = clsInputValidation::ReadVariable<string>("first name ? : ");
			client.lastName = clsInputValidation::ReadVariable<string>( "\nlast name ? : ");
		
			client.email = clsInputValidation::ReadVariable<string>("\nemail ? : ");
		
			client.Phone = clsInputValidation::ReadVariable<string>("\nenter phone ? : ");
		
			client.pinCode = clsInputValidation::ReadVariable<string>("\npin code ? : ");
		
			cout << "\n balance ? : ";
			client.accountBalance = clsInputValidation::ReadVariable<double>();
		
		}

public:
	
	static void AddNewClient() 
{
		if (!checkAccessRights(clsUsers::enPermissions::pAddClient))
		{
			return;
		}
    _DrawScreenHeader("\t Add new cliet list");

	string accountNumber;
	accountNumber = clsInputValidation::ReadVariable<string>("enter accountNumber \n");

	while (clsBankClient::IsClientExist(accountNumber))
	{
		accountNumber = clsInputValidation::ReadVariable<string>( "the account number already exist \n");
	}

	clsBankClient NewClient = clsBankClient::GetAddNewClientObject(accountNumber);

	_readclientinfo(NewClient);
	
	clsBankClient::enSaveResults saveResult;

	saveResult = NewClient.Save();

	switch (saveResult)
	{
	case clsBankClient::enSaveResults::svFailAccountNumber:
	{
		cout << ("already client exist");
		break;
	}
	case clsBankClient::enSaveResults::svSecceded:
	{
		cout << "added succeded \n";
		_printClientList(NewClient);
		break;
	}
	case clsBankClient::enSaveResults::svFaildEmptyObject:
	{
		cout << " Error account not saved becouse it‘s empty\n";
		break;
	}
	
	
	
	}
}



};

