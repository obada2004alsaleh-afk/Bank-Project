#pragma warning(disable : 4996)
#pragma once

#include<iostream>
#include <ctime>
#include<vector>
#include<string>
using namespace std;

class clsDate
{

    short _day, _month, _year;

public:

    void setDay(short d)
    {
        _day = d;
    }
    short getDay()
    {
        return _day;
    }

    __declspec(property(get = getDay, put = setDay)) short day;

    void setMonth(short m)
    {
        _month = m;
    }
    short getMonth()
    {
        return _month;
    }

    __declspec(property(get = getMonth, put = setMonth)) short month;

    void setYear(short y)
    {
        _year = y;
    }
    short getYear()
    {
        return _year;
    }

    __declspec(property(get = getYear, put = setYear)) short year;

    static string MonthShortName(short MonthNumber)
    {
        string Months[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
        return (Months[MonthNumber - 1]);
    }

    static  clsDate GetSystemDate()
    {

        clsDate Date;
        time_t t = time(0);
        tm* now = localtime(&t);
        short Day, Month, Year;

        Year = now->tm_year + 1900;
        Month = now->tm_mon + 1;
        Day = now->tm_mday;

        return clsDate(Day, Month, Year);


    }

    static  string GetSystemDateAndTime()
    {

        time_t t = time(0);
        tm* now = localtime(&t);
        short Day, Month, Year,Hours,minute,second;

        Year = now->tm_year + 1900;
        Month = now->tm_mon + 1;
        Day = now->tm_mday;
        Hours = now->tm_hour;
        minute = now->tm_min;
        second = now->tm_sec;

        return (to_string(Day)+"/" + to_string(Month)+"/" +to_string(Year)+" - " + 
            to_string(Hours)+":" +to_string(minute)+":" +to_string(second) );

    }
    clsDate()
    {

        time_t t = time(0);
        tm* now = localtime(&t);
        _year = now->tm_year + 1900;
        _month = now->tm_mon + 1;
        _day = now->tm_mday;
           
    }

    clsDate(int d, int m, int y)
    {
        _day = d;
        _month = m;
        _year = y;
    }
    clsDate(string date)
    {
        vector<string>vStringDate = SplitString(date, "/");

        _day = stoi(vStringDate[0]);
        _month = stoi(vStringDate[1]);
        _year = stoi(vStringDate[2]);


    }
    clsDate(short numberOfDay, short y)
    {
        short numberOfMonth = 0;
        short numberOfDayinTheMonth = 0;
        _year = y;

        while (numberOfDay >= numberOfDayinTheMonth)
        {
            numberOfMonth++;
            numberOfDayinTheMonth = NumberOfDaysInAMonth(numberOfMonth, y);
            numberOfDay -= numberOfDayinTheMonth;
        }
        _month = numberOfMonth + 1;
        _day = numberOfDay;
    }

    bool IsLastDayInMonth()
    {
        return (_day == NumberOfDaysInAMonth());
    }

    static  clsDate IncreaseDateByOneDay(clsDate date1)
    {
        if (date1._day == NumberOfDaysInAMonth(date1._month, date1._year))
        {
            if (IsLastMonthInYear(date1._month))
            {
                date1._month = 1;
                date1._day = 1;
                date1._year++;
            }
            else
            {
                date1._day = 1;
                date1._month++;
            }
        }
        else
        {
            date1._day++;
        }
        return date1;
    }
    void IncreaseDateByOneDay()
    {
        *this = IncreaseDateByOneDay(*this);
    }
    static void  SwapDates(clsDate& Date1, clsDate& Date2)
    {
        clsDate TempDate;
        TempDate = Date1;
        Date1 = Date2;
        Date2 = TempDate;
    }

    vector<string> SplitString(string S1, string Delim)
    {
        vector<string> vString;
        short pos = 0;
        string sWord;
        // define a string variable  // use find() function to get the position of the delimiters  
        while ((pos = S1.find(Delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos);
            // store the word  
            if (sWord != "")
            {
                vString.push_back(sWord);
            }

            S1.erase(0, pos + Delim.length());
        }
        if (S1 != "")
        {
            vString.push_back(S1);
        }

        return vString;


    }

    static bool isLeapYear(int Year)
    {
        return (Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0);
    }
    bool isLeapYear()
    {
        return isLeapYear(_year);
    }

    static bool IsLastMonthInYear(short Month)
    {
        return (Month == 12);
    }
    bool IsLastMonthInYear()
    {
        return IsLastMonthInYear(_month);
    }

    static short DayOfWeekOrder(short Day, short Month, short Year)
    {
        short a, y, m;
        a = (14 - Month) / 12;
        y = Year - a;
        m = Month + (12 * a) - 2;
        return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
    }
    short DayOfWeekOrder()
    {
        return DayOfWeekOrder(_day, _month, _year);
    }

    static short NumberOfDaysInAMonth(short Month, short Year)
    {
        if (Month < 1 || Month>12)
            return  0;
        int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
        return (Month == 2) ? (isLeapYear(Year) ? 29 : 28) : days[Month - 1];
    }
    short NumberOfDaysInAMonth()
    {
        return NumberOfDaysInAMonth(_month, _year);
    }


    static bool IsValidDate(clsDate date)
    {
        if (date.day < 1 || date.day>31)
            return false;
        if (date.month < 1 || date.month>12)
            return false;
        if (date.month == 2)
        {
            if (isLeapYear(date.year))
            {
                if (date.day > 29)
                    return false;
            }
            else
            {
                if (date.day > 28)
                    return false;
            }
        }

        short DaysInMonth = NumberOfDaysInAMonth(date.month, date.year);
        if (date.day > DaysInMonth)
            return   false;

        return true;
    }
    bool IsValidDate()
    {
        return IsValidDate(*this);
    }

    static bool IsDate1BeforeDate2(clsDate date1, clsDate date2)
    {

        return  (date1._year < date2._year) ? true : ((date2._year == date1._year) ? (date1._month < date2._month ? true : (date2._month == date1._month ? date1._day < date2._day : false)) : false);

    }
    bool  IsDate1BeforeDate2(clsDate date2)
    {
        return IsDate1BeforeDate2(*this, date2);
    }
    static string DateToString(clsDate date)
    {

        return to_string(date.day) + "/" + to_string(date.month) + "/" + to_string(date.year);
    }

    string DateToString()
    {
        return DateToString(*this);
    }
    void print()
    {
        cout << _day << "/" << _month << "/" << _year << endl;
    }
    static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
    {
        return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
    }
    bool IsDateAfterDate2(clsDate Date2)
    {
        return IsDate1AfterDate2(*this, Date2);
    }
    static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
    {
        if ((Date1.day == Date2.day) && (Date1.month == Date2.month) && (Date1.year == Date2.year))
        {
            return true;
        }
        return false;
    }
    static  void PrintMonthCalendar(short month, short year)
    {
        int NumberOfDays; // Index of the day from 0 to 6
        int current = DayOfWeekOrder(1, month, year);
        NumberOfDays = NumberOfDaysInAMonth(month, year);
        // Print the current month name  
        printf("\n  _______________%s_______________\n\n",
            MonthShortName(month).c_str());
        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");
        int i;
        for (i = 0; i < current; i++)
            printf("     ");
        for (int j = 1; j <= NumberOfDays; j++)
        {
            printf("%5d", j);
            if (++i == 7)
            {
                i = 0;
                printf("\n");
            }
        }

        printf("\n  _________________________________\n");
    }

    void PrintMonthCalendar()
    {
        PrintMonthCalendar(_month, _year);
    }

    static void printYearCalender(short year)
    {
        short month = 0;
        cout << "calender = " << year << endl;
        for (int i = 1; i <= 12; i++)
        {
            month = i;
            PrintMonthCalendar(month, year);
        }
    }
    void printYearCalender()
    {
        return printYearCalender(_year);
    }

    static int GetDifferenceInDays(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
    {
        int Days = 0;
        while (IsDate1BeforeDate2(Date1, Date2))
        {
            Days++;
            Date1 = IncreaseDateByOneDay(Date1);
        }
        return IncludeEndDay ? ++Days : Days;
    }

    static int myAgeInDay(clsDate date)
    {
        return GetDifferenceInDays(date, GetSystemDate());
    }


};

