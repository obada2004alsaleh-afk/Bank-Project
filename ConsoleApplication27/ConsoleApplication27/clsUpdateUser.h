#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUsers.h"
#include"clsInputValidation.h"

using namespace std;
class clsUpdateUser:protected clsScreen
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
	static void  ShowTextOfPermissions(short& Permissions)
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
	
	static int _ReadPermissionToset()
	{
		char check;
		int numberBitWise = 0;

		cout << "Do you Want Full Access ? y/n \n";
		cin >> check;
		if (check == 'Y' || check == 'y')
		{
			return -1;
		}

		cout << "Do You Want ToGive Access To \n";


		cout << "Show Client List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += clsUsers::enPermissions::pListClient;
		}
		cout << "Add Client List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += clsUsers::enPermissions::pAddClient;
		}
		cout << "Delete Client List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += clsUsers::enPermissions::pDeleteClient;
		}
		cout << "Update Client List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += clsUsers::enPermissions::pUpdateClient;
		}
		cout << "Find Client List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += clsUsers::enPermissions::pManageClient;
		}
		cout << "Transaction Client List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += 32;
		}
		cout << "Manage Client List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += clsUsers::enPermissions::pTransactionClient;
		}
		cout << "Login Regester List ? y/n\n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			numberBitWise += clsUsers::enPermissions::pRegesterLogin;
		}

		return numberBitWise;
	}

	static void _readUserInfo(clsUsers& User)
	{

		cout << "first name ? : ";
		User.FirstName = clsInputValidation::ReadVariable<string>();
		cout << "\nlast name ? : ";
		User.lastName = clsInputValidation::ReadVariable<string>();

		cout << "\nemail ? : ";
		User.email = clsInputValidation::ReadVariable<string>();

		cout << "\n phone ? : ";
		User.Phone = clsInputValidation::ReadVariable<string>();

		cout << "\nPassword ? : ";
		User.password = clsInputValidation::ReadVariable<string>();

		cout << "enter permissions\n";
		User.permission = _ReadPermissionToset();
	}

public:

	static void updateUser()
	{
		_DrawScreenHeader("\t The update page");
		string UserName;
		UserName = clsInputValidation::ReadVariable<string>("\n\nplese enter User Name : ");
		while (UserName == "Admin")
		{
			cout << "can not delete Admin \n\n";
			UserName = clsInputValidation::ReadVariable<string>("enter another User Name\n");

		}
		while (!clsUsers::IsUserExist(UserName))
		{
			UserName = clsInputValidation::ReadVariable<string>( "User Name is not found , chose another one : ");

		}
		clsUsers User = clsUsers::Find(UserName);
		_printUsersList(User);
		char check;
		cout << "update User \n";
		cout << "\n___________________\n";
		cout << "are you sure to Update User \n";
		cin >> check;
		if (check == 'y' || check == 'Y')
		{
			_readUserInfo(User);

			clsUsers::enSaveResults SaveResult;

			SaveResult = User.Save();

			switch (SaveResult)
			{
			case clsUsers::enSaveResults::svSecceded:
				cout << "\nUser updated succecfully\n";
				_printUsersList(User);
				break;

			case clsUsers::enSaveResults::svFaildEmptyObject:
				cout << "error User was not saved\n";
				break;

			}
		}
	}

};

