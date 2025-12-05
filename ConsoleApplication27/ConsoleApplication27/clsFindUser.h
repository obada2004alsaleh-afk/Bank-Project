#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUsers.h"
#include"clsInputValidation.h"
using namespace std;

class clsFindUser:protected clsScreen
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
		_ShowTextOfPermissions(user.permission);

	}
	static void  _ShowTextOfPermissions(const short& Permissions)
	{
		switch (Permissions)
		{
		case -1:
		{
			cout << "Permission : Full Access\n";
			break;
		}
		case 0:
		{
			cout << "Permissions : No Access\n";
			break;
		}

		default:
			if ((Permissions & static_cast<short>(clsUsers::enPermissions::pListClient)) == static_cast<short>(clsUsers::enPermissions::pListClient))
			{
				cout << "Show Client Access\n";
			}
			if ((Permissions & static_cast<short>(clsUsers::enPermissions::pAddClient)) == static_cast<short>(clsUsers::enPermissions::pAddClient))
			{
				cout << "Add Client Access\n";
			}
			if ((Permissions & static_cast<short>(clsUsers::enPermissions::pDeleteClient)) == static_cast<short>(clsUsers::enPermissions::pDeleteClient))
			{
				cout << "Delete Client Access\n";
			}
			if ((Permissions & static_cast<short>(clsUsers::enPermissions::pUpdateClient)) == static_cast<short>(clsUsers::enPermissions::pUpdateClient))
			{
				cout << "Update Client Access\n";
			}
			if ((Permissions & static_cast<short>(clsUsers::enPermissions::pFindClient)) == static_cast<short>(clsUsers::enPermissions::pFindClient))
			{
				cout << "Find Client Access\n";
			}
			if ((Permissions & static_cast<short>(clsUsers::enPermissions::pManageClient)) == static_cast<short>(clsUsers::enPermissions::pManageClient))
			{
				cout << "Manage client Access\n";
			}
			if ((Permissions & static_cast<short>(clsUsers::enPermissions::pTransactionClient)) == static_cast<short>(clsUsers::enPermissions::pTransactionClient))
			{
				cout << "Transaction Client Access\n";
			}
		}
	}

public:
	static void ShowFindUser()
	{
		_DrawScreenHeader("\t Find User Screen");
		cout << "plese enter User Name\n";
		string UserName = clsInputValidation::ReadVariable<string>();
		while (!clsUsers::IsUserExist(UserName))
		{
			cout << "User Name is not found , chose another one : ";
			UserName = clsInputValidation::ReadVariable<string>();

		}

		clsUsers User = clsUsers::Find(UserName);
		if (!User.IsEmpty())
		{
			cout << "user Found\n";
		}
		else
		{
			cout << "User not Found\n";
		}

		_printUsersList(User);
	}

};

