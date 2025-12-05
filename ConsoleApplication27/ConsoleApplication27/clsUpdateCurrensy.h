#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsInputValidation.h"
using namespace std;

class clsUpdateCurrensy : protected clsScreen
{

	static void _PrintCurrences(clsCurrency Currency)
	{
		cout << "Courrensy Card\n";
		cout << "_______________________________________\n";
		cout << "Country   : " << Currency.getCountryName() << endl;
		cout << "Code      : " << Currency.getPinCountry() << endl;
		cout << "Name      : " << Currency.getCurrencyName() << endl;
		cout << "Rate(1$)  : " << Currency.getPricing() << endl;
		cout << "_______________________________________\n";

	}

	static string _ReadCurrencyName()
	{
		string name;
		name = clsInputValidation::ReadVariable<string>("enter Currency Code");
		return name;
	}


public:

	static void UpdateCurrency()
	{
		_DrawScreenHeader("Update Currency");

		vector<clsCurrency>vCurrences = clsCurrency::GetCurrenciesList();
		char check;
		string nameCurrency;
		nameCurrency = _ReadCurrencyName();

		while (!clsCurrency::IsCurrencyExistByCode(nameCurrency))
		{
			cout << "Currensy Name Not Found ,enter another Currency name\n";
			nameCurrency = _ReadCurrencyName();

		}

		clsCurrency c = clsCurrency::FindFromPinCountry(nameCurrency);
		_PrintCurrences(c);
		float newrate;
		cout << "Are you sure Do You Want The Rate Of This Currency y/n ?";
		cin >> check;

		if (check == 'y' || check == 'Y')
		{
			cout << "Update Currency Rate :\n";
			cout << "______________________________\n";

			cout << "enter new Rate \n";
			cin >> newrate;
			c.UpdateRate(newrate);
			_PrintCurrences(c);
		}
	}
};

