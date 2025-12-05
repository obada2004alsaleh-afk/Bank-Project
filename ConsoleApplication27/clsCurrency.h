#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include"clsScreen.h"
#include"clsString.h"

using namespace std;

class clsCurrency :protected clsScreen
{
	enum enMode { EmptyMode = 0, UpdateMode = 1 };

	enMode _Mode;
	string _CountryName;
	string _PinCountry;
	string _CurrencyName;
	float _Rate;



	static clsCurrency _ConvertLineToObject(string line)
	{
		vector<string> vCurrency = clsString::SplitString(line, "#//#");

		return clsCurrency(enMode::UpdateMode, vCurrency[0], vCurrency[1], vCurrency[2], stof(vCurrency[3]));
	}
	static string _ConvertObjectToLine(clsCurrency currency, string seperator)
	{
		string line = "";
		line += currency._CountryName + seperator;
		line += currency._PinCountry + seperator;
		line += currency._CurrencyName + seperator;
		line += to_string(currency._Rate);

		return line;
	}
	static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrencys)
	{

		fstream MyFile;
		MyFile.open("Currencyy.txt", ios::out | ios::trunc);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsCurrency C : vCurrencys)
			{
				DataLine = _ConvertObjectToLine(C, "#//#");
				MyFile << DataLine << endl;



			}

			MyFile.close();

		}


	}
	static vector<clsCurrency>_LoadDataFromFile()
	{
		vector<clsCurrency>vCurrency;
		fstream MyFile;
		MyFile.open("Currencyy.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;

			while (getline(MyFile, line))
			{
				clsCurrency currency = _ConvertLineToObject(line);
				vCurrency.push_back(currency);
			}
		}
		MyFile.close();
		return vCurrency;
	}

	static clsCurrency _GetEmptyObject()
	{

		return clsCurrency(enMode::EmptyMode, "", "", "", 0);

	}
	void _Update()
	{
		vector<clsCurrency>vCurrency;
		vCurrency = _LoadDataFromFile();

		for (clsCurrency& c : vCurrency)
		{
			if (c._PinCountry == getPinCountry())
			{
				c = *this;
				break;
			}

		}
		_SaveCurrencyDataToFile(vCurrency);
	}
public:

	clsCurrency(enMode Mode, string CountryName, string PinCountry, string NameOfMany, float Pricing)
	{
		_Mode = Mode;
		_CountryName = CountryName;
		_PinCountry = PinCountry;
		_CurrencyName = NameOfMany;
		_Rate = Pricing;
	}

	bool IsImpty()
	{
		return _Mode == enMode::EmptyMode;
	}
	string getCountryName()
	{
		return _CountryName;
	}
	string getPinCountry()
	{
		return _PinCountry;
	}

	string getCurrencyName()
	{
		return _CurrencyName;
	}

	float getPricing()
	{
		return _Rate;
	}
	void UpdateRate(float Newrate)
	{
		_Rate = Newrate;
		_Update();
	}

	static clsCurrency FindFromCountryName(string CountryName)
	{
		CountryName = clsString::UpperAllString(CountryName);
		fstream MyFile;
		MyFile.open("Currencyy.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;

			while (getline(MyFile, line))
			{
				clsCurrency currency = _ConvertLineToObject(line);
				if (clsString::UpperAllString(currency._CountryName) == CountryName)
				{
					return currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyObject();
	}
	static clsCurrency FindFromPinCountry(string PinName)
	{
		PinName = clsString::UpperAllString(PinName);


		fstream MyFile;
		MyFile.open("Currencyy.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;

			while (getline(MyFile, line))
			{
				clsCurrency currency = _ConvertLineToObject(line);
				if (clsString::UpperAllString(currency._PinCountry) == PinName)
				{
					return currency;
				}
			}
			MyFile.close();
		}
		return _GetEmptyObject();
	}


	static bool IsCurrencyExistByCode(string CurrencyPin)
	{
		clsCurrency c1 = FindFromPinCountry(CurrencyPin);
		return(!c1.IsImpty());
	}


	static vector <clsCurrency> GetCurrenciesList()
	{
		return _LoadDataFromFile();
	}

	float ConvertToUSD(float Amount)
	{
		return float(Amount / getPricing());
	}
	float ConvertToOtherCurrency(float Amount, clsCurrency Currency2)
	{
		float AmountInUsd = ConvertToUSD(Amount);

		if (Currency2.getPinCountry() == "USD")
		{
			return AmountInUsd;
		}

		return float(AmountInUsd * Currency2.getPricing());

	}
};

