#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsDate.h"
#include"clsString.h"
#include"clsScreen.h"
#include<fstream>
#include<iomanip>
using namespace std;

class clsTrasferLog :protected clsScreen
{
	

	static void _printUserRecordLine(clsBankClient::stInfo LogenRegester)
	{
		cout << "| " << left << setw(24) << LogenRegester.timeAndDate;
		cout << "| " << left << setw(20) << LogenRegester.Acc_numSender;
		cout << "| " << left << setw(20) << LogenRegester.Acc_numresever;
		cout << "| " << left << setw(12) << LogenRegester.numberOfSend;
		cout << "| " << left << setw(15) << LogenRegester.Acc_BalanceSender;
		cout << "| " << left << setw(16) << LogenRegester.Acc_BalanceResever;
		cout << "| " << left << setw(15) << LogenRegester.userName;

	}



public:

	static void showTransfetLog()
	{

		vector<clsBankClient::stInfo>vClient = clsBankClient::ReadDataToFile_TransferLog();
	
		string Title = "\tLogin tranfer log List Screen";
		string sub = "\t\t ( " + to_string(vClient.size()) + ") Record(s)\n";
		_DrawScreenHeader(Title, sub);

		cout << "\n\n_____________________________________________________________________________________________________________\n\n";
		cout << "| " << left << setw(24) << "Date / time";
		cout << "| " << left << setw(20) << "Account sender";
		cout << "| " << left << setw(20) << "Account resever";
		cout << "| " << left << setw(12) << "numberOfSend";
		cout << "| " << left << setw(15) << "balanceofSender";
		cout << "| " << left << setw(15) << "balanceOfResever";
		cout << "| " << left << setw(15) << "username";
		cout << "\n\n_____________________________________________________________________________________________________________\n\n";


		if (vClient.size() == 0)
		{
			cout << "\t\t\tnot found a data int the file \n";
		}
		else
		{
			for (clsBankClient::stInfo login : vClient)
			{
				_printUserRecordLine(login);
				cout << endl;
			}

		}






	}


};

