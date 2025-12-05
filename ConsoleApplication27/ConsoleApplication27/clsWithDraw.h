#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsInputValidation.h"
#include"clsScreen.h"

using namespace std;

class clsWithDraw : protected clsScreen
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

	static void withDraw()
	{
		_DrawScreenHeader("\tWithDraw screen");
		double numberDeposte = 0;
		char check;
		string AccountNumber;
		AccountNumber = clsInputValidation::ReadVariable<string>("enter accountNumber to check ?");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "account number " << AccountNumber << " does not exist \n";
			AccountNumber = clsInputValidation::ReadVariable<string>("enter Account number");
		}
		clsBankClient client = clsBankClient::Find(AccountNumber);

		_printClientList(client);

		cout << "Are you sure to WithDraw number ? y/n ?";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			cout << "\nenter WithDraw number ";
			numberDeposte = clsInputValidation::ReadVariable<double>();

			if (client.WithDraw(numberDeposte) == false)
			{
				cout << "can not withDraw\n";
				cout << "Amount to withdraw = " << numberDeposte << endl;
				cout << "Your Balance = " << client.accountBalance;
			}
			else
			{
				cout << "\nAmout WithDraw succesfully \n";
				cout << "New balance = " << client.accountBalance << endl;
			}
		}
		else
		{
			cout << "operation was cancelled\n";
		}
	}

};

