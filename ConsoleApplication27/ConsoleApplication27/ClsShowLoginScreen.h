#pragma once
#include<iostream>
#include"clsMainScreen.h"
#include"Global.h"
#include"clsLoginFile.h"


class ClsShowLoginScreen :protected clsScreen
{

	static bool _Login()
	{
		bool LoginFaild = false;


		string UserName, Password;
		short count = 0;

		do
		{

			if (LoginFaild)
			{
				 count++;

				cout << "\nInvalid Username/password \n";
				cout << "You Have " << (3 - count) << " Faild Trials \n";
				
			}

			if (count == 3)
			{
				cout << "You Are lockecd after 3 failed trsils \n";
				return false;
			}
			UserName = clsInputValidation::ReadVariable<string>("\nenter UserName ? \n");
			Password = clsInputValidation::ReadVariable<string>("enter password\n");
			
			 CurrentUser = clsUsers::Find(UserName, Password);
		
			LoginFaild = CurrentUser.IsEmpty();



		} while (LoginFaild);
	
     	CurrentUser.RegesterLogin();
		clsMainScreen::mainScreen();
	
		return true;

	}
	
public:
	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t\tLogin Screen");
		return _Login();

	

		
	
	}
};

