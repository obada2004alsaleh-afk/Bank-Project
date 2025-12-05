#pragma once
#include<iostream>
#include"clsMainScreen.h"
#include"clsCurrencesList.h"
#include"clsFindCurrency.h"
#include"clsUpdateCurrensy.h"
#include"clsCalculatorScree.h"
using namespace std;

class clsCurrencyMenue : protected clsScreen
{
	enum enCurrency { List = 1, find = 2, updateRate = 3, calculater = 4, mainMenue = 5 };

	static short _ReadNumber()
	{
		short Number = clsInputValidation::ReadNumberBetween<short>(1, 5,"Invalid Number ,enter number between 1 To 5");
		return Number;
	}

	static void _showListCurrencies()
	{
		clsCurrencesList::ShowListCurrences();
	}

	static void _FindCurrencies()
	{
		clsFindCurrency::FindCurrences();
	}
	static void _showUpdateRate()
	{
		clsUpdateCurrensy::UpdateCurrency();
	}
	static void _showCurrenciesCalculater()
	{
		clsCalculatorScree::CalculatorScreen();
	}

	static void _GoToTheCurrenciesMenue()
	{
		system("pause");
		CurrencyScreen();
	}



	static void CurrencyMenue(enCurrency currency)
	{

		switch (currency)
		{
		case enCurrency::List:
		{
			system("cls");
			_showListCurrencies();
			_GoToTheCurrenciesMenue();
		    break;
		}
		case enCurrency::find:
		{
			system("cls");
			_FindCurrencies();
			_GoToTheCurrenciesMenue();
			break;
		}
		case enCurrency::updateRate:
		{
			system("cls");
			_showUpdateRate();
			_GoToTheCurrenciesMenue();
			break;
		}
		case enCurrency::calculater:
		{
			system("cls");
			_showCurrenciesCalculater();
			_GoToTheCurrenciesMenue();
			break;
		}

		case enCurrency::mainMenue:
		{


		}

		}

	}

public:


	static void CurrencyScreen()
	{


		system("cls");
		_DrawScreenHeader("Currency Exchange Main Screen\n");

		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t\t\tCurrency Exchange  Menue\n";
		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";

		cout << "\t\t\t\t [1] List Currencies \n";
		cout << "\t\t\t\t [2] Find Currencies \n";
		cout << "\t\t\t\t [3] Update rate  \n";
		cout << "\t\t\t\t [4] Currency calculater \n";
		cout << "\t\t\t\t [5] Main menue  \n";
		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";

		CurrencyMenue(enCurrency(_ReadNumber()));


	}
};

