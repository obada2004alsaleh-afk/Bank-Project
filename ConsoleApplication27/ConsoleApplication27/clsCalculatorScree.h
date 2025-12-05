#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidation.h"

using namespace std;

class clsCalculatorScree : protected clsScreen
{

	static void _PrintCurrencyCard(clsCurrency Currency , string message="currecy Card")
	{
		cout << message<<endl;
		cout << "_______________________________________\n";
		cout << "Country   : " << Currency.getCountryName() << endl;
		cout << "Code      : " << Currency.getPinCountry() << endl;
		cout << "Name      : " << Currency.getCurrencyName() << endl;
		cout << "Rate(1$)  : " << Currency.getPricing() << endl;
		cout << "_______________________________________\n";

	}

	static void _PrintCalculationResult(float Amount,clsCurrency currencyFrom,clsCurrency CurrencyTo)
	{
		_PrintCurrencyCard(currencyFrom, "Convert From");

		float AmountInUSD = currencyFrom.ConvertToUSD(Amount);
		cout << Amount << " " << currencyFrom.getPinCountry() << " = " << AmountInUSD << " USD " << endl;

		if (CurrencyTo.getPinCountry() == "USD")
		{
			return;
		}

		cout << "\n Converting from USD to : \n";

		_PrintCurrencyCard(CurrencyTo, "Convert To");

		float AmountInCurrency2 = currencyFrom.ConvertToOtherCurrency(Amount, CurrencyTo);
		
		cout << Amount << " " << currencyFrom.getPinCountry() << " = " << AmountInCurrency2 << " "<<CurrencyTo.getPinCountry() << endl;
   
	}

	static clsCurrency _GetCurrency(string message)
	{

		string currencyCode;

		currencyCode = clsInputValidation::ReadVariable<string>(message);

		while (!clsCurrency::IsCurrencyExistByCode(currencyCode))
		{
			cout << "Invalis Code\n";
			currencyCode = clsInputValidation::ReadVariable<string>(message);
		}

		clsCurrency currency = clsCurrency::FindFromPinCountry(currencyCode);
		return currency;

	}
	static float _ReadAmountToExchange()
	{
		float Amount;
		cout << "plese enter Positive Amount\n";
		Amount = clsInputValidation::ReadVariable<float>();
		return Amount;
	}

public:

	static void CalculatorScreen()
	{


		char check = 'y';

		while (check == 'y' || check == 'Y')
		{
			system("cls");
			_DrawScreenHeader("Calculator Currency Screen");
			clsCurrency CodeName1 = _GetCurrency("plese enter Currecy 1 Code");
			clsCurrency CodeName2 = _GetCurrency("plese enter Currecy 2 Code");

			float Amount = _ReadAmountToExchange();

			_PrintCalculationResult(Amount,CodeName1,CodeName2);

			cout << "Do you want other operation ? y/n\n";
			cin >> check;
		}
	}
};

