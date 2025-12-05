#pragma once
#include<string>
#include<iostream>
using namespace std;
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
#include "Global.h"
#include<vector>
#include<fstream>

class clsBankClient : public clsPerson
{

	
	enum enMode{EmptyMode=0 , UpdateMode=1, addMode=2};
	enMode _Mode;

	string _Accountnumber;
	float _AccountBalance;
	string _pinCode;
	bool _check = false;

	static clsBankClient _ConvertLineToClientObject(string line,string seperater="#//#")
	{
		vector<string>vClientData;
		vClientData = clsString::SplitString(line,seperater);
		
		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3]
			, vClientData[4], vClientData[5], stoi(vClientData[6]))
			;


	}
	static vector<clsBankClient>_LoadClientDataFromFile()
	{

		vector<clsBankClient>vClient;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{

			string line;

			while (getline(MyFile, line))
			{

				clsBankClient client = _ConvertLineToClientObject(line);
				vClient.push_back(client);

			}
			MyFile.close();
		}
	
		return vClient;
	
	}
	static string _CovetClientObjectToLine(clsBankClient client, string lineSeperator = "#//#")
	{
		string line="";
		line += client.FirstName + lineSeperator;
		line += client.lastName + lineSeperator;
		line += client.email + lineSeperator;
		line += client.Phone + lineSeperator;
		line += client.AccountNumber() + lineSeperator;
		line += client.pinCode + lineSeperator;
		line += to_string(client.accountBalance) ;
	    
		return line;	
	}
    static void _SaveClientDataToFile(vector<clsBankClient>vClient)
	 {
		fstream MyFile;
		MyFile.open("Clients.txt",ios::out);
		string DataLine;

		if (MyFile.is_open())
		{
			
			for (clsBankClient c : vClient)
			{
				if (c.check == false)
				{
					DataLine = _CovetClientObjectToLine(c);
					MyFile << DataLine << endl;
				}
			}
		}
		MyFile.close();
	
	  }

    void _Update()
	{


		vector<clsBankClient>_vClient;
		_vClient = _LoadClientDataFromFile();
	
		for (clsBankClient& x : _vClient)
		{

			if (x.AccountNumber() == AccountNumber())
			{
				x = *this;
				break;
			}
		
		}
	
		_SaveClientDataToFile(_vClient);
	}
	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
    void _AddNew()
	  {
		_AddDataLineToFile(_CovetClientObjectToLine(*this));
      }
	static void _AddDataLineToFile(string stDataLine)
	 {
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);
		string DataLine;

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;
		}
		
		MyFile.close();

	 }

	string _PrepareLoginRecord(clsBankClient clientresver,float Amount,string userName, string seperator = "#//#")
	{
		string lineRecord = "";
		lineRecord = clsDate::GetSystemDateAndTime() + seperator;
		lineRecord += AccountNumber() + seperator;
		lineRecord += clientresver.AccountNumber() + seperator;
		lineRecord += to_string(Amount)+seperator;

		lineRecord += to_string(accountBalance) + seperator;
		lineRecord += to_string(clientresver.accountBalance) + seperator;
		lineRecord += userName;
		return lineRecord;
	}
 
	
	struct stInfo;
    static stInfo ConvertLineToObject(string line)
	 {
		 stInfo info;
		 vector<string>vClient = clsString::SplitString(line, "#//#");
		 info.timeAndDate = vClient[0];
		 info.Acc_numSender = vClient[1];
		 info.Acc_numresever = vClient[2];
		 info.numberOfSend = stof(vClient[3]);
		 info.Acc_BalanceSender = stof(vClient[4]);
		 info.Acc_BalanceResever = stof(vClient[5]);
		 info.userName = vClient[6];
		 return info;
	 }
public:
	
	void Deposit(double amount)
	{
		if (amount > 0)
		{
			_AccountBalance += amount;
			Save();
		}
	}
	bool WithDraw(double amount)
	{
		if (amount > _AccountBalance)
		{
			return false;
		}
		else if(amount>0)
		{
			_AccountBalance -= amount;
			Save();
			return true;
		}
		return false;
	}
	static float GettotalBalances()
	{
		vector<clsBankClient>vClient;
		vClient = clsBankClient::GetClientList();
	
		float totalBalane = 0;
	
		for (clsBankClient client : vClient)
		{
			totalBalane += client.accountBalance;
		}

		return totalBalane;
	}
	static vector<clsBankClient>GetClientList()
	{

		vector<clsBankClient>vClient = _LoadClientDataFromFile();
		return vClient;
	}
	clsBankClient():clsPerson("","","","")
	{
		_Mode =UpdateMode;
		_Accountnumber = "";
		_AccountBalance = 0;
		_pinCode = "";
	};
	struct stInfo
	 {
		 string timeAndDate;
		 string Acc_numSender;
		 string Acc_numresever;
		 float numberOfSend = 0;
		 float Acc_BalanceSender = 0;
		 float Acc_BalanceResever = 0;
		 string userName;

	 };
    bool Delete()
	{

		 vector<clsBankClient>vClient;
		 vClient = _LoadClientDataFromFile();
		 bool found = false;
		 for (clsBankClient& s : vClient)
		 {
			 if (s.AccountNumber() == _Accountnumber)
			 {
				 found = true;
				 s.check = true;
				 break;
			 }
		 }

		 if (found == true)
		 {
			 _SaveClientDataToFile(vClient);
			 *this = _GetEmptyClientObject();
		 }

		 return found;
			 
			 
	}
	clsBankClient(enMode Mode, string firstname, string lastName, string email, string phone, string accountNumber, string pinCode, float AccountBalance) :
		clsPerson(firstname, lastName, email, phone)
	{
		_Mode = Mode;
		_Accountnumber = accountNumber;
		_AccountBalance = AccountBalance;
		_pinCode = pinCode;
	}
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	string AccountNumber()
	{
		return _Accountnumber;
	}
	void setCheck(bool check)
	{
		_check = check;
	}
	bool getCheck()
	{
		return _check;
	}
	__declspec(property(get = getCheck, put = setCheck))bool check;
	void setPinCode(string pinCode)
	{
		_pinCode = pinCode;
	}
	string getPinCode()
	{
		return _pinCode;
	}
	__declspec(property(get = getPinCode, put = setPinCode))string pinCode;
	void setAccountBalance(float accountBalance)
	{
		_AccountBalance = accountBalance;
    }
	float getAccountBalance()
	{
		return _AccountBalance;
	}
	__declspec(property(get = getAccountBalance, put = setAccountBalance))float accountBalance;
	/*
	* no UI related code inside object
	void Print()
	{
		cout << "\n Client card:";
		cout << "\n____________________________";
		cout << "\nFirst name        : " << FirstName;
		cout << "\nlast name         : " << lastName;
		cout << "\nfullName name     : " << fullName();
		cout << "\n email            : " << email;
		cout << "\n phone            : " << Phone;
		cout << "\nacc number        : " << _Accountnumber;
		cout << "\npassword          : " << _pinCode;
		cout << "\nbalance           : " << _AccountBalance;
		cout << "\n___________________________\n";
	}
	*/
	static clsBankClient Find(string accountNumber)
	{
		vector<clsBankClient>vClient;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsBankClient client1 = _ConvertLineToClientObject(line);
				if (client1.AccountNumber() == accountNumber)
				{
					MyFile.close();
					return client1;
             	}
				vClient.push_back(client1);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}
	static clsBankClient Find(string accountNumber, string pinCode)
	{
		vector<clsBankClient>vClient;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsBankClient client = _ConvertLineToClientObject(line);
				if (client.AccountNumber() == accountNumber &&client.pinCode == pinCode)
				{
					MyFile.close();
					return client;
				}
				vClient.push_back(client);
			}

			MyFile.close();
		}
		return _GetEmptyClientObject();
	}
	static bool IsClientExist(string accountNumber)
	{
		clsBankClient client = clsBankClient::Find(accountNumber);
		return (!client.IsEmpty());
	}
	enum enSaveResults {svFaildEmptyObject=0 , svSecceded=1 , svFailAccountNumber=2};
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
			if (clsBankClient::IsClientExist(_Accountnumber))
			{
				return enSaveResults::svFailAccountNumber;
		    }
			_AddNew();
			_Mode = enMode::UpdateMode;
			return enSaveResults::svSecceded;

		}
		}
	}
	static clsBankClient GetAddNewClientObject(string accountNumber)
	{

		return clsBankClient(enMode::addMode, "", "", "", "", accountNumber, "", 0);
		//return add mode
	}


	bool Tranfer(float Amount, clsBankClient &DestinationClient,string userName)
	{

		if (Amount > accountBalance)
			return false;
		
		WithDraw(Amount);
		DestinationClient.Deposit(Amount);
		ReadInfoToFile(Amount, DestinationClient,userName);
		return true;

	}

	 void ReadInfoToFile(float Amount,clsBankClient client,string userName)
	{
		
		string line;

		 line = _PrepareLoginRecord(client,Amount, userName);

		fstream MyFile;
		MyFile.open("Tranfer.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			MyFile << line << endl;
			MyFile.close();
		}


	}

	
	 static vector<stInfo>ReadDataToFile_TransferLog()
	 {
		 vector<stInfo>vClient;
		 fstream MyFile;
		 MyFile.open("Tranfer.txt", ios::in);

		 if (MyFile.is_open())
		 {
			 string line;

			 stInfo info;
			 while (getline(MyFile, line))
			 {
				 info = ConvertLineToObject(line);
				 vClient.push_back(info);
			 }
		 }

		 MyFile.close();
		 return vClient;
	 }

};

