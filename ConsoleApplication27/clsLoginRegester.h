#pragma once
#include<iostream>
#include<string>
#include"clsScreen.h"
#include"clsUsers.h"
#include<fstream>

using namespace std;


class clsLoginRegester : protected clsScreen
{
	static void _printUserRecordLine(clsUsers::stLogenRegester LogenRegester)
	{
		cout << "| " << left << setw(30) << LogenRegester.DateAndTime;
		cout << "| " << left << setw(25) << LogenRegester.Username;
		cout << "| " << left << setw(10) << LogenRegester.Password;
		cout << "| " << left << setw(12) << LogenRegester.permisions;

	}
	
	

public:

	static void ShowLoginRegester()
	{
		if (!checkAccessRights(clsUsers::enPermissions::pRegesterLogin))
		{
			return;
		}
		vector<clsUsers::stLogenRegester>vUser= clsUsers::GetLoginRegester();
		string Title = "\tLogin Regeste List Screen";
		string sub = "\t\t ( " + to_string(vUser.size()) + ") Record(s)\n";
		_DrawScreenHeader(Title, sub);


		cout << "\n\n_____________________________________________________________________________________________________\n\n";
		cout << "| " << left << setw(30) << "Date / time  ";
		cout << "| " << left << setw(25) << "User Name ";
		cout << "| " << left << setw(10) << "Password  ";
		cout << "| " << left << setw(12) << "permissions   ";
		cout << "\n_____________________________________________________________________________________________________\n\n";

		if (vUser.size() == 0)
		{
			cout << "\t\t\tnot found a data int the file \n";
		}
		else
		{
			for (clsUsers::stLogenRegester login : vUser)
			{
				_printUserRecordLine(login);
				cout << endl;
			}

		}




	}



};