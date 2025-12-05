#pragma once
#include<iostream>
#include "clsInputValidation.h"
#include "clsDeposieScreen.h"
#include "clsWithDraw.h"
#include "clsTotalBalance.h"
#include "clsMainScreen.h"
#include "clsTransferSenderToResever.h"
#include "clsTrasferLog.h"

using namespace std;

class clsTransactionScreen : protected clsScreen
{
enum enTransaction{Deposit=1,WithDraw=2,TotalBalance=3,TransferSenderToResever=4 ,transferLog=5 , BackMainMenue=6};

static short _readNumber()
{
	short number;
	number = clsInputValidation::ReadNumberBetween(1, 6, "enter number Between 1 to 6 \n");
	return number;
}
static void _showDepositScreen()
{
	clsDeposieScreen::showDepositScreen();
}
static void _showWithDrawScreenScreen()
{
	clsWithDraw::withDraw();
}
static void _showTotalBalanceScreen()
{
	clsTotalBalance::showTotalBalances();
}
static void _GoToBackTransactionMenue()
{
	cout << setw(37) << left << "" << "\n\tPress any key to go back to Transaction Main Menue...\n";
	system("pause>0");
	TransactionScreen();
}
static void _showTransferLogScreen()
{
	clsTrasferLog::showTransfetLog();
}
static void _showTransferScreen()
{
	clsTransferSenderToResever::TransferSenderToResever();
}
static void _TransactionMenue(enTransaction choice)
{
	switch (choice)
	{
	case enTransaction::Deposit:
	{
		system("cls");
		_showDepositScreen();
		_GoToBackTransactionMenue();
		break;
	}
	case enTransaction::WithDraw:
	{
		system("cls");
		_showWithDrawScreenScreen();
		_GoToBackTransactionMenue();
		break;
	}
	case enTransaction::TotalBalance:
	{
		system("cls");
		_showTotalBalanceScreen();
		_GoToBackTransactionMenue();
		break;
	}
	case enTransaction::TransferSenderToResever:
	{
		system("cls");
		_showTransferScreen();
		_GoToBackTransactionMenue();
		break;
	}
	case enTransaction::transferLog:
	{
		system("cls");
		_showTransferLogScreen();
		_GoToBackTransactionMenue();

		break;
	}
	case enTransaction::BackMainMenue:
	{
	
	}
	
	}

}

public:

	static void TransactionScreen()
	{
			system("cls");
			if (!checkAccessRights(clsUsers::enPermissions::pTransactionClient))
			{
				return;
			}
			_DrawScreenHeader("\t\tTransaction screen");
			cout << "\n\n\t\t\t____________________________________________\n";
			cout << "\t\t\t____________________________________________\n";
			cout << "\t\t\t\t\tTransaction  Menue\n";
			cout << "\t\t\t____________________________________________\n";
			cout << "\t\t\t____________________________________________\n";

			cout << "\t\t\t\t [1] Deposite \n";
			cout << "\t\t\t\t [2] WithDraw \n";
			cout << "\t\t\t\t [3] TotalBalance  \n";
			cout << "\t\t\t\t [4] Trensfer  \n";
			cout << "\t\t\t\t [5] Trensfer log \n";
			cout << "\t\t\t\t [6] Main menue  \n";

			cout << "\t\t\t____________________________________________\n";
			cout << "\t\t\t____________________________________________\n";

			_TransactionMenue(enTransaction(_readNumber()));

		}

};

