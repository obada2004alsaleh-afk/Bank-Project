#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include <string>
#include"clsScreen.h"
#include"clsClientListScreen.h"
#include "clsAddNewClient.h"
#include "clsDeleteClient.h"
#include"clsUpdateClient.h"
#include"clsFindClient.h"
#include"clsTransactionScreen.h"
#include"clsManageUserScreen.h"
#include"Global.h"
#include"clsLoginRegester.h"
#include"clsCurrencyMenue.h"
using namespace std;

class clsMainScreen : protected clsScreen 
{
	enum enClienChoice{Show=1 ,Add=2, Delete=3, Update=4, Find=5, Transaction=6, Manage=7,LoginRegester=8,currency=9, logout=10};

	static void  _ShowAllClientScreen()
	{
		clsClientListScreen::showClientList();
	}
	static void _ShowAllLoginRegester()
	{
		clsLoginRegester::ShowLoginRegester();
	}
	static void  _ShowAddNewClientScreen()
	{
		clsAddNewClient::AddNewClient();
	}
	static void  _ShowDeleteClientScreen()
	{
		clsDeleteClient::deleteClient();
	}
	static void  _ShowUpdateClientScreen()
	{
		clsUpdateClient::updateClient();
	}
	static void  _ShowFindClientScreen()
	{
		clsFindClient::ShowFindClient();
	}
	static void  _ShowManageClientScreen()
	{	
		clsManageUserScreen::ManageScreen();

	}
	static void  _ShowTransactionClientScreen()
	{
		clsTransactionScreen::TransactionScreen();
	}
	static void  _ShowCurrencyScreen()
	{
		clsCurrencyMenue::CurrencyScreen();
	}
	static void  _Logout()
	{
		CurrentUser = clsUsers::Find("", "");
	}
	static void _GoToBackMenue()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

		system("pause>0");
		mainScreen();

	}
	static void Message()
	{
		cout << "____________________________________\n";
		cout << "Access Deneid! Contact Your Admin \n";
		cout << "____________________________________\n";


	}
	static bool checkFoundpermission(short Permission,clsUsers::enPermissions enPermisionsCheck)
	{
		return  (!((CurrentUser.permission & static_cast<short>(enPermisionsCheck)) == static_cast<short>(enPermisionsCheck)));
		
	}
	static void _MainMenue(enClienChoice enChoice)
	{

		switch (enChoice)
		{

		case enClienChoice::Add : 
			system("cls");
			_ShowAddNewClientScreen();
			_GoToBackMenue();
			break;
		case enClienChoice::Show:
			system("cls");
			_ShowAllClientScreen();
			_GoToBackMenue();
			break;
		case enClienChoice::Delete:
			system("cls");
			_ShowDeleteClientScreen();
			_GoToBackMenue();
			break;
		case enClienChoice::Find:
			system("cls");
			_ShowFindClientScreen();
			_GoToBackMenue();
			break;
		case enClienChoice::Update:
			system("cls");
			_ShowUpdateClientScreen();
			_GoToBackMenue();
			break;
		case enClienChoice::Manage:
			system("cls");
			_ShowManageClientScreen();
			_GoToBackMenue();
			break;
		case enClienChoice::Transaction:
			system("cls");
			_ShowTransactionClientScreen();
			_GoToBackMenue();
			break;
		case enClienChoice::LoginRegester:
		{
			system("cls");
			_ShowAllLoginRegester();
			_GoToBackMenue();
			break;
		}
		case enClienChoice::currency:
		{
			system("cls");
			_ShowCurrencyScreen();
			_GoToBackMenue();
			break;
		}
		case enClienChoice::logout:
			system("cls");
			_Logout();
			break;

		}






	}

	static short _ReadMainMenueOption()
	{
		cout << "Choice What Do You Want To Do ? [1 To 10] ? \n";
		short number = clsInputValidation::ReadNumberBetween(1, 10, "plese enter number between 1 to 10");
		return number;
	}

public:
	
    
	static void mainScreen()
	{
		system("cls");
		_DrawScreenHeader("\t\tMain screen");


		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t\t\tMain  Menue\n";
		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";

		cout << "\t\t\t\t [1] show client list \n";
		cout << "\t\t\t\t [2] Add New client \n";
		cout << "\t\t\t\t [3] Delete client  \n";
		cout << "\t\t\t\t [4] Update client Info \n";
		cout << "\t\t\t\t [5] Find client  \n";
		cout << "\t\t\t\t [6] Transaction \n";
		cout << "\t\t\t\t [7] Manage User \n";
		cout << "\t\t\t\t [8] Login Regester \n";
		cout << "\t\t\t\t [9] Currency Object \n";
		cout << "\t\t\t\t [10] Logout \n";

		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";

		_MainMenue(enClienChoice(_ReadMainMenueOption()));
		
		
		
	}



};

