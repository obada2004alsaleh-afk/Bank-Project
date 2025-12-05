#pragma once
#include<iostream>
#include<vector>
#include<String>
#include<fstream>
#include"Global.h"
#include"clsDate.h"
#include"clsBankClient.h"


using namespace std;
class clsLoginFile
{
	string _DateAndTime;
	string _username;
	string _password;
	short _permission;


public:
	static string _CovetClientObjectToLine(clsLoginFile client, string lineSeperator = "#//#")
	{
		string line = "";
		line += client._DateAndTime + lineSeperator;
		line += client._username + lineSeperator;
		line += client._password + lineSeperator;
		line += to_string(client._permission);

		return line;
	}
	static void _SaveClientDataToFile(clsLoginFile login)
	{
		fstream MyFile;
		MyFile.open("RegesterLogin.txt", ios::out | ios::app);
		string DataLine;

		if (MyFile.is_open())
		{

					DataLine = _CovetClientObjectToLine(login);
					MyFile << DataLine << endl;
			
		}
		MyFile.close();

	}




};

