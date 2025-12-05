#pragma once
#include <iostream>
using namespace std;
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "clsScreen.h"
#include "clsUsers.h"


class clsAddnewUserScreen :protected clsScreen
{
	static void _printUserList(clsUsers User)
	{
		cout << "Users Card: \n";
		cout << "_________________\n";
		cout << "FirstName : " << User.FirstName << endl;
		cout << "LastName : " << User.lastName << endl;
		cout << "FullName : " << User.fullName() << endl;
		cout << "Email : " << User.email << endl;
		cout << "Phone : " << User.Phone << endl;
		cout << "User Name : " << User.userName << endl;
		cout << "Password : " << User.password << endl;
		cout << "Permissions : "   << User.permission << endl;

	}
	static int _ReadPermissionToset()
	{
		char check;
		int numberBitWise=0;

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

		User.FirstName = clsInputValidation::ReadVariable<string>("first name ? : ");
		User.lastName = clsInputValidation::ReadVariable<string>("\nlast name ? : ");

		User.email = clsInputValidation::ReadVariable<string>( "\nemail ? : ");

		User.Phone = clsInputValidation::ReadVariable<string>("\n phone ? : ");

		User.password = clsInputValidation::ReadVariable<string>( "\nPassword ? : ");

		cout << "enter permissions\n";
		User.permission = _ReadPermissionToset();
	}

public:

	static void AddNewUser()
	{
		int numberBitWise=0;
	
		_DrawScreenHeader("\t Add new User list");
		string UserName="";
		UserName = clsInputValidation::ReadVariable<string>("enter UserName \n");

		while (clsUsers::IsUserExist(UserName))
		{
			UserName = clsInputValidation::ReadVariable<string>( "the User Name already exist \n");
		}

		clsUsers NewUser = clsUsers::GetAddNewUserObject(UserName);
	
		
		_readUserInfo(NewUser);
  			
		clsUsers::enSaveResults saveResult;

		saveResult = NewUser.Save();

		switch (saveResult)
		{
		case clsUsers::enSaveResults::svFailAccountNumber:
		{
			cout << ("already User exist");
			break;
		}
		case clsUsers::enSaveResults::svSecceded:
		{
			cout << "added succeded \n";
			_printUserList(NewUser);
			break;
		}
		case clsUsers::enSaveResults::svFaildEmptyObject:
		{
			cout << " Error account not saved becouse it‘s empty\n";
			break;
		}

		}

		}
	



};

