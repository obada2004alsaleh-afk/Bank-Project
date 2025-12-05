#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUsers.h";
#include"clsInputValidation.h"
using namespace std;

class clsDeleteScreen :protected clsScreen
{

	static void _printUsersList(clsUsers user)
	{
		cout << "Client Card: \n";
		cout << "_________________\n";
		cout << "FirstName : " << user.FirstName << endl;
		cout << "LastName : " << user.lastName << endl;
		cout << "FullName : " << user.fullName() << endl;
		cout << "Email : " << user.email << endl;
		cout << "Phone : " << user.Phone << endl;
		cout << "User Name : " << user.userName << endl;
		cout << "Password : " << user.password << endl;
		cout << "Permissions : " << user.permission << endl;

	}


public:
	static void deleteUser()
	{
		char Check;

		_DrawScreenHeader("\t the Delete Page");
		string UserName;
	
		UserName = clsInputValidation::ReadVariable<string>( "enter User Name \n");
		while (UserName == "Admin")
		{
			cout << "can not delete Admin \n\n";
			UserName = clsInputValidation::ReadVariable<string>("enter another User Name\n");

		}
		while (!clsUsers::IsUserExist(UserName))
		{
			UserName = clsInputValidation::ReadVariable<string>("the User Name not found , plese enter another account number \n");
		}

		clsUsers User = clsUsers::Find(UserName);
		_printUsersList(User);
		cout << "\n Are you sure delete User ?  \n";
		cin >> Check;

		if (Check == 'y' || Check == 'Y')
		{

			if (User.Delete())
			{
				cout << "User delete succefully \n";
				_printUsersList(User);
			}
			else
			{
				cout << "Error User was Not Delete \n";
			}
		}
	}


};

