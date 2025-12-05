#pragma once
#include<iostream>
#include"clsInputValidation.h"
#include"clsBankClient.h"
using namespace std;

class clsDeposieScreen :protected clsScreen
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
	static void showDepositScreen()
	{
		_DrawScreenHeader("\tdeposite screen");
		double numberDeposte = 0;
		char check;
		string AccountNumber;
		AccountNumber = clsInputValidation::ReadVariable<string>("enter accountNumber to check ?");
		
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "account number " << AccountNumber << " does not exist \n";
			AccountNumber = clsInputValidation::ReadVariable<string>("");
		}
		clsBankClient client = clsBankClient::Find(AccountNumber);
		
		_printClientList(client);

		cout << "Are you sure to deposite number ? y/n ?";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			cout << "\nenter Deposite number ";
			numberDeposte = clsInputValidation::ReadVariable<double>();
		  
			client.Deposit(numberDeposte);
			cout << "\nAmout deposite succesfully \n";
			cout << "New balance = " << client.accountBalance << endl;
		}
		else
		{
			cout << "operation was cancelled\n";
		}
	}




};

