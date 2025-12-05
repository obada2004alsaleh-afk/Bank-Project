#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsInputValidation.h"

using namespace std;

class clsTransferSenderToResever :protected clsScreen
{

	static void _printClientList(clsBankClient client)
	{
		cout << "Client Card: \n";
		cout << "_________________\n";
		cout << "FullName : " << client.fullName() << endl;
		cout << "Acc.Number : " << client.AccountNumber() << endl;
		cout << "Acc.Balance : " << client.accountBalance << endl;
		cout << "_________________\n";

	}



	static string ReadClientinfo(string message)
	{
	
		string AccountNumber = clsInputValidation::ReadVariable<string>(message);
		
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			AccountNumber = clsInputValidation::ReadVariable<string>("The AccountNumber is not exist , enter another account Number\n");
			
		}
		return AccountNumber;


    }

	static float ReadAmount(clsBankClient sourceClient)
	{
	    float amount;
		cout << "enter Transfet Amount \n";
		amount = clsInputValidation::ReadVariable<double>();

		while (amount > sourceClient.accountBalance ||amount<=0)
		{
			cout << "balance not enough \n";
			amount = clsInputValidation::ReadVariable<double>();

		}
		return amount;
	}

	static bool checkAccountNumberInEqualOrNot(string AccountNumberSender , string AccountNumberResever)
	{
		return AccountNumberSender == AccountNumberResever;
	}

public:

	static void TransferSenderToResever()
	{
		_DrawScreenHeader("Transfer screen");
		clsBankClient clientSender = clsBankClient::Find(ReadClientinfo("enter account number from"));
		_printClientList(clientSender);

		clsBankClient clientResever = clsBankClient::Find(ReadClientinfo("enter account number to"));
		while (checkAccountNumberInEqualOrNot(clientSender.AccountNumber(), clientResever.AccountNumber()))
		{
			cout << "Sender and receiver account numbers cannot be the same, please re-enter. \n";
			 clientResever = clsBankClient::Find(ReadClientinfo("enter account number to"));
		}
			_printClientList(clientResever);

		double DepositeNumber = ReadAmount(clientSender);


 		char check='f';
		
	
			

	           cout << "\n\nAre you sure Deposite number to " << clientResever.fullName() << endl;
		       cin >> check;

		       if (check == 'y' || check == 'Y')
		       {

				   if (clientSender.Tranfer(DepositeNumber, clientResever,CurrentUser.userName))
				   {
                     cout << "Trancfer done succesfully \n";
				   }
				   else
				   {
					   cout << "tranfer failed\n";
				   }
				
				   _printClientList(clientResever);
				   cout << endl;
				   _printClientList(clientSender);

			   }

		}

	

};

