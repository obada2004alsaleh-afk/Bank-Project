#pragma once
#include<iostream>
#include "clsDate.h"

class clsInputValidation
{
public:

	template<typename t>
	 static t ReadVariable(string message = "Invalid number , enter number again\n")
	{
		t  Variable ;
		cout << message << endl;
		while (!(cin >> Variable))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << message;

		}
		return Variable;
	}

	 template<typename T, typename R>
	static R IsNumberBetween(T number, T from, T to)
	 {
		 return static_cast<R>(number >= from && number <= to);
	 }


	template<typename T, typename R>

	static T IsDateBetween(R date1, R dateFrom, R dateTo)
	{
		if ((R::IsDate1AfterDate2(date1, dateFrom) || R::IsDate1EqualDate2(date1, dateFrom))
			&&
			(R::IsDate1BeforeDate2(date1, dateTo) || R::IsDate1EqualDate2(date1, dateTo))
			)
		{
			return true;
		}
		
		//Date>=To && Date<=From
		if ((R::IsDate1AfterDate2(date1, dateTo) || R::IsDate1EqualDate2(date1, dateTo))
			&&
			(R::IsDate1BeforeDate2(date1, dateFrom) || R::IsDate1EqualDate2(date1, dateFrom))
			)
		{
			return true;
		}

		return false;
	}



	template<typename T>
	static T ReadNumberBetween(T from, T to, string message)
	{
		T number = 0;

		cout << "enter number between " << from << "to" << to << endl;
		cin >> number;

		while (number > to || number < from)
		{
			cout << message << endl;
			cin >> number;
		}

		return number;
	}

	static bool IsValidDate(clsDate date)
	{
		return clsDate::IsValidDate(date);

	}

};