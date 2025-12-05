#pragma once

#include<string>
#include<iostream>
using namespace std;


class clsPerson
{
	string _FirstName;
	string _LastName;
	string _Email;
	string _Phone;


public:

	clsPerson(string FirstName,string LastName,string Email,string Phone)
	{
		_FirstName = FirstName;
		_LastName = LastName;
		_Email = Email;
		_Phone = Phone;
	}
	void setFirstName(string firstName)
	{
		_FirstName = firstName;
	}
	string getFirstName()
	{
		return _FirstName;
	}
	__declspec(property(get = getFirstName, put = setFirstName))string FirstName;
	void setLastName(string lastName)
	{
		_LastName = lastName;
	}
	string getLastName()
	{
		return _LastName;
	}
	__declspec(property(get = getLastName, put = setLastName))string lastName;
	string fullName()
	{
		return _FirstName + " " + _LastName;
	}
	void setEmail(string email)
	{
		_Email = email;
	}
	string getEmail()
	{
		return _Email;
	}
	__declspec(property(get = getEmail, put = setEmail))string email;
	void setPhone(string Phone)
	{
		_Phone = Phone;
	}
	string getphone()
	{
		return _Phone;
	}
	__declspec(property(get = getphone, put = setPhone))string Phone;












};

