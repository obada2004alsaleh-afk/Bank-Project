#pragma once
#include<iostream>
#include<iomanip>
#include"clsCurrency.h"
#include"clsScreen.h"

using namespace std;
class clsCurrencesList :protected clsScreen
{

	static void printCurrences(clsCurrency Currency)
	{
		cout << setw(8) << left << "" << "| " << setw(30) << left << Currency.getCountryName();
		cout << "| " <<left<< setw(8)  << Currency.getPinCountry();
		cout << "| " << setw(45) << left << Currency.getCurrencyName();
		cout << "| " << setw(10) << left << Currency.getPricing();

	}


public:

	static void ShowListCurrences()
	{
		vector<clsCurrency>vCurecy = clsCurrency::GetCurrenciesList();

		string Title = "\t  Currencies List Screen";
		string SubTitle = "\t    (" + to_string(vCurecy.size()) + ") Currency.";

		_DrawScreenHeader(Title, SubTitle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(30) << "Country";
		cout << "| " << left << setw(8) << "Code";
		cout << "| " << left << setw(45) << "Name";
		cout << "| " << left << setw(10) << "Rate/(1$)";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

		if (vCurecy.size() == 0)
		{
			cout << "No Currences available In The Sysytem\n";
		}
		else
		{
			for (clsCurrency c : vCurecy)
			{
				printCurrences(c);
				cout << endl;
			}
		}

	}

};

