#pragma once
#include<iostream>
#include<iomanip>
#include"clsCurrency.h"
#include"clsInputValidation.h"

using namespace std;

class clsFindCurrency : protected clsScreen
{
	enum enChoiseFind { Code = 1, Country = 2 };

	static void _PrintCurrences(clsCurrency Currency)
	{
		cout << "Courrensy Card\n";
		cout << "_______________________________________\n";
		cout << "Country   : " << Currency.getCountryName()<<endl;
		cout << "Code      : " << Currency.getPinCountry()<<endl;
		cout << "Name      : " << Currency.getCurrencyName()<<endl;
		cout << "Rate(1$)  : " << Currency.getPricing()<<endl;
		cout << "_______________________________________\n";

	}

	static void _ShowResult(clsCurrency c)
	{
		if (!c.IsImpty())
		{
			cout << "currency found\n";
			_PrintCurrences(c);
		}
		else
		{
			cout << "currences not found\n";
		}
	}

public:

	static void FindCurrences()
	{
		_DrawScreenHeader("find Currency");
		short answer;
		cout << "\n Find Bt :[1] Code or [2]Country\n";
		answer = clsInputValidation::ReadNumberBetween(1, 2, "invalid number , enter number between 1 To 2 \n");
        
		if (answer == 1)
		{
			string CurrencyCode;
			CurrencyCode = clsInputValidation::ReadVariable<string>("plese enter CurrencyCode ? ");
			clsCurrency c = clsCurrency::FindFromPinCountry(CurrencyCode);
			_ShowResult(c);
		}
		else
		{
			string Country;
			Country = clsInputValidation::ReadVariable<string>("plese enter Country ? ");
			clsCurrency c = clsCurrency::FindFromCountryName(Country);
			_ShowResult(c);


		}

	}
};

