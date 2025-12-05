#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include"clsperson.h"
#include"clsString.h"
#include"clsDate.h"

using namespace std;

class clsUsers : public clsPerson
{


	enum enMode { EmptyMode = 0, UpdateMode = 1, addMode = 2 };
	enMode _Mode;

	string _UserName;
	string _Password;
	int _permissions;
	bool _checkForDeleted = false;



	static clsUsers _ConvertLineToUsersObject(string line, string seperater = "#//#")
	{
		vector<string>vUsersData;
		vUsersData = clsString::SplitString(line, seperater);
		return clsUsers(enMode::UpdateMode, vUsersData[0], vUsersData[1], vUsersData[2], vUsersData[3]
			, vUsersData[4], decription(vUsersData[5]), stoi(vUsersData[6]))
			;


	}
	struct stLogenRegester;
	static stLogenRegester _ConvertLineToLoginsObject(string line, string seperater = "#//#")
	{
		vector<string>vUsersData;
		vUsersData = clsString::SplitString(line, seperater);
		stLogenRegester loginRegester;
		loginRegester.DateAndTime = vUsersData[0];
		loginRegester.Username = vUsersData[1];
		loginRegester.Password = decription(vUsersData[2]);
		loginRegester.permisions = stoi(vUsersData[3]);

		return loginRegester;


	}
	static vector<clsUsers>_LoadUserDataFromFile()
	{

		vector<clsUsers>vClient;
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open())
		{

			string line;

			while (getline(MyFile, line))
			{
				clsUsers Users = _ConvertLineToUsersObject(line);
				vClient.push_back(Users);

			}
			MyFile.close();
		}
		return vClient;

	}
	static string _CovetUsersObjectToLine(clsUsers user, string lineSeperator = "#//#")
	{
		string line = "";
		line += user.FirstName + lineSeperator;
		line += user.lastName + lineSeperator;
		line += user.email + lineSeperator;
		line += user.Phone + lineSeperator;
		line += user._UserName + lineSeperator;
		line += Encription(user._Password) + lineSeperator;
		line += to_string(user._permissions);

		return line;
	}
	static void _SaveUsersDataToFile(vector<clsUsers>vUser)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out);
		string DataLine;

		if (MyFile.is_open())
		{

			for (clsUsers c : vUser)
			{
				if (c._checkForDeleted == false)
				{
					DataLine = _CovetUsersObjectToLine(c);
					MyFile << DataLine << endl;
				}
			}
		}
		MyFile.close();

	}
	void _Update()
	{


		vector<clsUsers>_vClient;
		_vClient = _LoadUserDataFromFile();

		for (clsUsers& x : _vClient)
		{

			if (x._UserName == _UserName)
			{
				x = *this;
				break;
			}

		}

		_SaveUsersDataToFile(_vClient);
	}
	static clsUsers _GetEmptyUserObject()
	{
		return clsUsers(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	void _AddNew()
	{
		_AddDataLineToFile(_CovetUsersObjectToLine(*this));
	}
	static void _AddDataLineToFile(string stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);
		string DataLine;

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;
		}

		MyFile.close();

	}
	string _PrepareLoginRecord(string seperator = "#//#")
	{
		string lineRecord = "";
		lineRecord = clsDate::GetSystemDateAndTime() + seperator;
		lineRecord += userName + seperator;
		lineRecord += Encription(password) + seperator;
		lineRecord += to_string(permission);
		return lineRecord;
	}




public:
	clsUsers() :clsPerson("", "", "", "")
	{
		_Mode = UpdateMode;
		_UserName = "";
		_Password = "";
		_permissions = 0;
	};
	enum enPermissions {
		All = -1, pListClient = 1, pAddClient = 2, pDeleteClient = 4, pUpdateClient = 8,
		pFindClient = 16, pTransactionClient = 32, pManageClient = 64, pRegesterLogin = 128
	};

	clsUsers(enMode Mode, string firstname, string lastName, string email, string phone, string userName, string password, int permissions) :
		clsPerson(firstname, lastName, email, phone)
	{
		_Mode = Mode;
		_UserName = userName;
		_Password = password;
		_permissions = permissions;
	}
	static string Encription(string password)
	{
		int key = 2;
		for (int i = 0; i < password.length(); i++)
		{
			password[i] += char((int(password[i])) + key);

		}
		return password;
	}

	static string decription(string password)
	{
		int key = 2;

		for (int i = 0; i < password.length(); i++)
		{
			password[i] = char(int(password[i]) - key);

		}
		return password;
	}

	struct stLogenRegester
	{
		string DateAndTime;
		string Username;
		string Password;
		int permisions;

	};

	bool Delete()
	{

		vector<clsUsers>vUser;
		vUser = _LoadUserDataFromFile();
		bool found = false;
		for (clsUsers& s : vUser)
		{
			if (s._UserName == _UserName)
			{
				found = true;
				s._checkForDeleted = true;
				break;
			}
		}

		if (found == true)
		{
			_SaveUsersDataToFile(vUser);
			*this = _GetEmptyUserObject();
		}

		return found;


	}



	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	void setUserName(string userName)
	{
		_UserName = userName;
	}
	string getUserName()
	{
		return _UserName;
	}
	__declspec(property(get = getUserName, put = setUserName))string userName;
	void setPassword(string password)
	{
		_Password = password;
	}
	string getPassword()
	{
		return _Password;
	}
	__declspec(property(get = getPassword, put = setPassword))string password;
	void setPermmision(int permission)
	{
		_permissions = permission;
	}
	short getPermission()
	{
		return _permissions;
	}
	__declspec(property(get = getPermission, put = setPermmision))short permission;
	static clsUsers Find(string UserName)
	{
		vector<clsUsers>vClient;
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);
		if (MyFile.is_open())
		{
			string line;

			while (getline(MyFile, line))
			{
				clsUsers User = _ConvertLineToUsersObject(line);
				if (User.userName == UserName)
				{
					MyFile.close();
					return User;
				}
				vClient.push_back(User);
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}
	static clsUsers Find(string UserName, string Password)
	{
		vector<clsUsers>vClient;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);
		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsUsers User = _ConvertLineToUsersObject(line);
				if (User.userName == UserName && User.password == Password)
				{
					MyFile.close();
					return User;
				}
				vClient.push_back(User);
			}
			
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}
	static bool IsUserExist(string UserName)
	{
		clsUsers User = clsUsers::Find(UserName);
		return (!User.IsEmpty());
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSecceded = 1, svFailAccountNumber = 2 };
	enSaveResults Save()
	{

		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			return enSaveResults::svFaildEmptyObject;
		}

		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResults::svSecceded;
			break;
		}
		case enMode::addMode:
		{
			if (clsUsers::IsUserExist(_UserName))
			{
				return enSaveResults::svFailAccountNumber;
			}
			_AddNew();
			_Mode = enMode::UpdateMode;
			return enSaveResults::svSecceded;

		}
		}
	}

	static vector<clsUsers>GetUserList()
	{

		vector<clsUsers>vUser = _LoadUserDataFromFile();
		return vUser;
	}
	static clsUsers GetAddNewUserObject(string UserName)
	{

		return clsUsers(enMode::addMode, "", "", "", "", UserName, "", 0);
		//return add mode
	}

	bool checkAccessPermison(enPermissions permisoins)
	{
		if (this->permission == enPermissions::All)
			return true;
		if ((permisoins & this->permission) == permisoins)
			return true;
		else
			return false;

	}
	void RegesterLogin()
	{
		string stDataLine = _PrepareLoginRecord();
		fstream MyFile;
		MyFile.open("RegesterLogin.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			MyFile << stDataLine << endl;
			MyFile.close();
		}
	}

	static vector<stLogenRegester>GetLoginRegester()
	{
		vector<stLogenRegester>vLogin;
		fstream MyFile;
		MyFile.open("regesterLogin.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;
			stLogenRegester login;

			while (getline(MyFile, line))
			{
				login = _ConvertLineToLoginsObject(line);
				vLogin.push_back(login);
			}

		}

		MyFile.close();
		return vLogin;
	}





};

