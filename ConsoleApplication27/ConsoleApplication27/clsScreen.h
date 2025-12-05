#pragma once
#include<iostream>
#include"clsUsers.h"
#include"Global.h"
#include"clsDate.h"


using namespace std;

class clsScreen
{
protected:
	static void _DrawScreenHeader(string title, string subTitle="")
	{
        cout << "\t\t\t___________________________________________";
        cout << "\n\n\t\t  " << title;
        if (subTitle != "")
        {
            cout << "\n\t\t  " << subTitle;
        }
 
        cout << "\n\t\t\t___________________________________________\n\n";
    
        
        cout << "\n\t\t\t User : " << CurrentUser.userName << endl;
        cout << "\n\t\t\t Date : " << clsDate::DateToString(clsDate())<<endl;
    
    }
    
    static bool checkAccessRights(clsUsers::enPermissions Permissions)
    {
        if (!CurrentUser.checkAccessPermison(Permissions))
        {
            cout << "\t\t\t________________________________________________________\n";
            cout << "\t\t\t\t Access Denied ! Contact Your Admin \n";
            cout << "\t\t\t________________________________________________________\n";
            return false;
        }
        return true;



    }




};

