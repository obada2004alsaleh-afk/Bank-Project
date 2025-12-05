#pragma once
#include <iostream>
#include <vector>
using namespace std;
class clsString
{
private:
	string _Value;
	char _character;

public:

	clsString()
	{
		_Value = "";
		_character = ' ';
	}

	clsString(string Value)
	{
		_Value = Value;
	}
	clsString(char character)
	{
		_character = character;
	}

	void SetChar(char character)
	{
		_character = character;
	}
	char GetChar()
	{
		return _character;
	}
	void SetValue(string Value)
	{
		_Value = Value;
	}

	string GetValue()
	{
		return _Value;
	}

	__declspec(property(get = GetValue, put = SetValue)) string Value;
	__declspec(property(get = GetChar, put = SetChar)) char character;

	static short CountWords(string S1) {
		string delim = " ";
		// delimiter  
		short Counter = 0;
		short pos = 0;
		string sWord; // define a string variable  // use find() function to get the position of the  delimiters
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos); // store the word 
			if (sWord != "")
			{
				Counter++;
			} //erase() until positon and move to next 
			S1.erase(0, pos + delim.length());
		}
		if
			(S1 != "")
		{
			Counter++;
			// it counts the last word of the string. 
		}
		return Counter;
	}
	short CountWords()
	{
		return CountWords(_Value);
	};


	static void PrintFirstLetterOfEachWord(string S1)
	{
		bool isFirstLetter = true;
		cout << "\nFirst letters of this string: \n";
		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isFirstLetter)
			{
				cout << S1[i] << endl;
			}
			isFirstLetter = (S1[i] == ' ' ? true : false);
		}

	}
	void PrintFirstLetterOfEachWord()
	{
		PrintFirstLetterOfEachWord(_Value);
	}


	static string UpperFirstLetterOfEachWord(string S1)
	{
		bool isFirstLetter = true;

		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isFirstLetter)
			{
				S1[i] = toupper(S1[i]);
			}

			isFirstLetter = (S1[i] == ' ');
		}

		return S1;
	}
	string UpperFirstLetterOfEachWord()
	{
		return UpperFirstLetterOfEachWord(_Value);
	}


	static string  LowerFirstLetterOfEachWord(string S1)
	{
		bool isFirstLetter = true;
		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isFirstLetter)
			{
				S1[i] = tolower(S1[i]);
			}
			isFirstLetter = (S1[i] == ' ' ? true : false);
		}
		return S1;
	}
	string  LowerFirstLetterOfEachWord()
	{
		return  LowerFirstLetterOfEachWord(_Value);
	}

	static string  UpperAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = toupper(S1[i]);
		}
		return S1;
	}
	string UpperAllString()
	{
		return UpperAllString(_Value);
	}


	static string  LowerAllString(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = tolower(S1[i]);
		}
		return S1;
	}
	string LowerAllString()
	{
		return LowerAllString(_Value);
	}


	static char  InvertLetterCase(char char1)
	{
		return isupper(char1) ? tolower(char1) : toupper(char1);
	}
	char InvertLetterCase()
	{
		return InvertLetterCase(_character);
	}


	static string  InvertAllStringLettersCase(string S1)
	{
		for (short i = 0; i < S1.length(); i++)
		{
			S1[i] = InvertLetterCase(S1[i]);
		}

		return S1;
	}
	string InvertAllStringLettersCase()
	{
		return InvertAllStringLettersCase(_Value);
	}



	enum enWhatToCount
	{
		SmallLetters = 0, CapitalLetters = 1, All = 3
	};
	static short CountLetters(string S1, enWhatToCount WhatToCount = enWhatToCount::All)
	{
		if (WhatToCount == enWhatToCount::All)
		{
			return S1.length();
		}
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (WhatToCount == enWhatToCount::CapitalLetters && isupper(S1[i]))
				Counter++;
			if (WhatToCount == enWhatToCount::SmallLetters && islower(S1[i]))
				Counter++;
		}

		return Counter;
	}
	short CountLetters()
	{
		return CountLetters(_Value);
	}



	static short  CountLetter(string S1, char Letter)
	{
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (S1[i] == Letter)
				Counter++;
		}
		return Counter;
	}
	short CountLetter()
	{
		return CountLetter(_Value, _character);
	}


	static short  CountLetterrr(string S1, char Letter, bool MatchCase = true)
	{
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (MatchCase)
			{
				if (S1[i] == Letter)
					Counter++;
			}
			else
			{
				if (tolower(S1[i]) == tolower(Letter))
					Counter++;
			}
		}
		return Counter;
	}
	short CountLetterrr()
	{
		return CountLetterrr(_Value, _character);
	}



	static bool IsVowel(char Ch1)
	{
		Ch1 = tolower(Ch1);
		return ((Ch1 == 'a') || (Ch1 == 'e') || (Ch1 == 'i') || (Ch1 == 'o') || (Ch1 == 'u'));
	}
	bool IsVowel()
	{
		return  IsVowel(_character);
	}


	static short  CountVowels(string S1)
	{
		short Counter = 0;
		for (short i = 0; i < S1.length(); i++)
		{
			if (IsVowel(S1[i]))
				Counter++;
		}
		return Counter;
	}
	short CountVowels()
	{
		return CountVowels(_Value);
	}


	static void PrintVowels(string S1)
	{
		cout << "\nVowels in string are: ";
		for (short i = 0; i < S1.length(); i++)
		{
			if (IsVowel(S1[i]))
				cout << S1[i] << "    ";
		}
	}
	void PrintVowels()
	{
		PrintVowels(_Value);
	}



	static void PrintEachWordInString(string S1)
	{

		string delim = " "; // delimiter  
		cout << "\nYour string wrords are: \n\n";
		short pos = 0;
		string sWord;
		// define a string variable 
		// // use find() function to get the position of the delimiters  
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos);
			// store the word   
			if (sWord != "")
			{
				cout << sWord << endl;
			}
			S1.erase(0, pos + delim.length());  /* erase() until positon and move to next word. */
		}
		if (S1 != "")
		{

			cout << S1 << endl; // it print last word of the string.  
		}

	}
	void PrintEachWordInString()
	{
		PrintEachWordInString(_Value);
	}


	static vector<string> SplitString(string S1, string Delim)
	{
		vector<string> vString;
		short pos = 0;
		string sWord; // define a string variable

		// use find() function to get the position of the delimiters
		while ((pos = S1.find(Delim)) != string::npos) {
			sWord = S1.substr(0, pos); // store the word

			if (sWord != "") {
				vString.push_back(sWord); // add non-empty word to vector
			}

			S1.erase(0, pos + Delim.length()); // erase until position and move to next word
		}

		if (S1 != "") {
			vString.push_back(S1); // it adds the last word of the string
		}

		return vString;
	}
	vector<string> SplitString()
	{
		return  SplitString(_Value," ");
	}


	static string TrimLeft(string S1) {
		for (short i = 0; i < S1.length(); i++) {
			if (S1[i] != ' ') {
				return S1.substr(i, S1.length() - i);
			}
		}
		return "";
	}
	string TrimLeft()
	{
		return TrimLeft(_Value);


	}
	
	
	static string TrimRight(string S1) {
		for (short i = S1.length() - 1; i >= 0; i--) {
			if (S1[i] != ' ') {
				return S1.substr(0, i + 1);
			}
		}
		return "";
	}
	string TrimRight()
	{
		return TrimRight(_Value);


	}



	static string Trim(string S1) {
		return TrimLeft(TrimRight(S1));
	}
	string trim()
	{
		return Trim(_Value);
	}

	static string JoinString(vector<string> vString, string Delim)
	{
		string S1 = "";

		for (string& s : vString) {
			S1 = S1 + s + Delim;
		}

		return S1.substr(0, S1.length() - Delim.length()); // إزالة الفاصل الزائد في النهاية
	}
	string JoinString()
	{
         vector<string>vString;
	     string dlime="";
		return JoinString(vString,dlime);
	}
 

	static string joinString(string arrString[], short Length, string Delim) 
	{
		string S1 = "";

		for (short i = 0; i < Length; i++) {
			S1 = S1 + arrString[i] + Delim;
		}

		if (Length > 0) {
			return S1.substr(0, S1.length() - Delim.length()); // حذف الفاصل الأخير
		}

		return ""; // إذا كانت المصفوفة فارغة
	}
	string joinString()
	{
		
		string *arr=nullptr ;
		short length = 0;
		string dlime="";
		return joinString(arr,length,dlime);
	}



   static string ReverseWordsInString(string S1) {
		vector<string> vString;
		string S2 = "";
		vString = SplitString(S1, " ");
		// declare iterator
		vector<string>::iterator iter = vString.end();
		while (iter != vString.begin()) {
			--iter;
			S2 += *iter + " ";
		}
		S2 = S2.substr(0, S2.length() - 1); // remove last space
		return S2;
	}
   string ReverseWordsInString()
   {
	   return ReverseWordsInString(_Value);
   }

  static  string NumberToText(int Number)
   {
	   if (Number == 0)
	   {
		   return "";
	   }

	   if (Number >= 1 && Number <= 19)
	   {
		   string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
							"Eight","Nine","Ten","Eleven","Twelve","Thirteen",
							"Fourteen","Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };
		   return arr[Number] + " ";
	   }

	   if (Number >= 20 && Number <= 99)
	   {
		   string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
		   return arr[Number / 10] + " " + NumberToText(Number % 10);
	   }

	   if (Number >= 100 && Number <= 199)
	   {
		   return "One Hundred " + NumberToText(Number % 100);
	   }

	   if (Number >= 200 && Number <= 999)
	   {
		   return NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
	   }

	   if (Number >= 1000 && Number <= 1999)
	   {
		   return "One Thousand " + NumberToText(Number % 1000);
	   }

	   if (Number >= 2000 && Number <= 999999)
	   {
		   return NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
	   }

	   if (Number >= 1000000 && Number <= 1999999)
	   {
		   return "One Million " + NumberToText(Number % 1000000);
	   }

	   if (Number >= 2000000 && Number <= 999999999)
	   {
		   return NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
	   }

	   if (Number >= 1000000000 && Number <= 1999999999)
	   {
		   return "One Billion " + NumberToText(Number % 1000000000);
	   }
	   else
	   {
		   return NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
	   }
   }

   int ReadNumber()
   {
	   int Number;
	   cout << "\nEnter a Number? ";
	   cin >> Number;
	   return Number;
   }

   static string ReplaceWordInStringUsingBuiltInFunction(string S1, string StringToReplace, string sRepalceTo)
   {
	   short pos = S1.find(StringToReplace);
	   while (pos != std::string::npos) {
		   S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);
		   pos = S1.find(StringToReplace); // find next
	   }
	   return S1;
   }
   string ReplaceWordInStringUsingBuiltInFunction()
   {
	   string StringToReplace="";
	   string sRepalceTo = "";
	   string pos = 0;
	   return ReplaceWordInStringUsingBuiltInFunction(pos, StringToReplace, sRepalceTo);
   }


   static string ReplaceWordInStringUsingSplit(string S1, string StringToReplace, string sRepalceTo, bool MatchCase = true) 
   {
	   vector<string> vString = SplitString(S1, " ");

	   for (string& s : vString) {
		   if (MatchCase)
		   {
			   if (s == StringToReplace) {
				   s = sRepalceTo;
			   }
		   }
		   else 
		   {
			   if (LowerAllString(s) == LowerAllString(StringToReplace)) {
				   s = sRepalceTo;
			   }
		   }
	   }

	   return JoinString(vString, " ");
   }
   string ReplaceWordInStringUsingSplit()
   {
	   string StringToReplace = "";
	   string sRepalceTo = "";
	   string pos = 0;
	   return ReplaceWordInStringUsingSplit(pos, StringToReplace, sRepalceTo);
   }



   static string RemovePunctuationsFromString(string S1) {
	   string S2 = "";

	   for (short i = 0; i < S1.length(); i++) {
		   if (!ispunct(S1[i])) {
			   S2 += S1[i];
		   }
	   }

	   return S2;
   }
   string RemovePunctuationsFromString()
   {
	   return RemovePunctuationsFromString(_Value);
   }





};





