#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidation.h"
#include"clsListUserscreen.h"
#include"clsAddnewUserScreen.h"
#include"clsDeleteScreen.h"
#include"clsUpdateUser.h"
#include"clsFindUser.h"
using namespace std;

class clsManageUserScreen:protected clsScreen
{
	enum enManageUserScreen{ ListUserScreen=1 ,AddNewUserScreen=2, DeleteNewUserScreen=3,UpdateNewUserScreen=4, FindNewUserScreen=5, MainMenue=6};

	static int  _ReadNumber()
	{
		int number = 0;
		number = clsInputValidation::ReadNumberBetween(1, 6, "Invalid number , enter number between 1 to 6");
		return number;
	}


	static void _ShowListUser()
	{
		clsListUserscreen::showUserList();
	}

	static void _ShowAddUser()
	{
		clsAddnewUserScreen::AddNewUser();
	}
	static void _ShowDeleteUser()
	{
		clsDeleteScreen::deleteUser();
	}

    static void _ShowUpdateUser()
	{
		clsUpdateUser::updateUser();
	}

    static void _ShowFindUser()
	{
		//cout << "Find User \n";
		clsFindUser::ShowFindUser();
	}

	static void _BackManageUserScreen()
	{
		system("pause");
		ManageScreen();
	}
	static void _ManageMenue(enManageUserScreen ManageUser)
	{
		switch (ManageUser)
		{
			case enManageUserScreen::ListUserScreen:
			{
				system("cls");
				_ShowListUser();
				_BackManageUserScreen();
				break;
			}

			case enManageUserScreen::AddNewUserScreen:
			{
				system("cls");
				_ShowAddUser();
				_BackManageUserScreen();
				break;
			}

			case enManageUserScreen::DeleteNewUserScreen:
			{
				system("cls");
				_ShowDeleteUser();
				_BackManageUserScreen();
				break;
			}

			case enManageUserScreen::UpdateNewUserScreen:
			{
				system("cls");
				_ShowUpdateUser();
				_BackManageUserScreen();
				break;
			}

			case enManageUserScreen::FindNewUserScreen:
			{
				system("cls");
				_ShowFindUser();
				_BackManageUserScreen();
				break;
			}
			case enManageUserScreen::MainMenue:
			{

			}
		}



	}	

public:


	static void ManageScreen()
	{

		system("cls");
		if (!checkAccessRights(clsUsers::enPermissions::pManageClient))
		{
			return;
		}
		_DrawScreenHeader("\t\tManage screen");
		cout << "\n\n\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t\t\tManage  Menue\n";
		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";

		cout << "\t\t\t\t [1] List User \n";
		cout << "\t\t\t\t [2] Add User  \n";
		cout << "\t\t\t\t [3] Delete User  \n";
		cout << "\t\t\t\t [4] Update User  \n";
		cout << "\t\t\t\t [5] Find User  \n";
		cout << "\t\t\t\t [6] Back Main Menue  \n";

		cout << "\t\t\t____________________________________________\n";
		cout << "\t\t\t____________________________________________\n";

		_ManageMenue(enManageUserScreen(_ReadNumber()));

	}



	

};

