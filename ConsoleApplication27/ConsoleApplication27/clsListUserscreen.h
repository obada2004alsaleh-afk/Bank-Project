#pragma once
#include<iostream>
#include<vector>
#include"clsUsers.h"
#include"clsScreen.h"
#include<string>
#include<iomanip>
using namespace std;

class clsListUserscreen:protected clsScreen
{

	static void _printUserRecordLine(clsUsers User)
	{
        cout << "| " << left << setw(20) << User.userName;
		cout << "| " << left << setw(25) << User.fullName();
		cout << "| " << left << setw(25) << User.email;
		cout << "| " << left << setw(15) << User.Phone;
		cout << "| " << left << setw(10) << User.password;
		cout << "| " << left << setw(12) << User.permission;
	
	}

public:

	static void showUserList()
	{
		vector<clsUsers>vUser;
		vUser = clsUsers::GetUserList();

		string title = "\t Users List Screen";
		string subTitle = "\t (" + to_string(vUser.size()) + ") User \n";
		_DrawScreenHeader(title, subTitle);
		cout << "\n\n_____________________________________________________________________________________________________\n\n";
		cout << "| " << left << setw(20) << "user Name  ";
		cout << "| " << left << setw(25) << "Full Name ";
		cout << "| " << left << setw(25) << "email ";
		cout << "| " << left << setw(15) << "phone ";
		cout << "| " << left << setw(10) << "Password  ";
		cout << "| " << left << setw(12) << "permissions   ";
		cout << "\n_____________________________________________________________________________________________________\n\n";


		if (vUser.size() == 0)
		{
			cout << "\t\t\tnot found a data int the file \n";
		}
		else
		{
			for (clsUsers User : vUser)
			{
				_printUserRecordLine(User);
				cout << endl;
			}

		}
	}


};

