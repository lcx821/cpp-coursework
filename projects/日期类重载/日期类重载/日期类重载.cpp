#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Date {
public:
	/* 默认构造函数，以fullyear的形式给出年月日，默认值为1990年1月1日，同时设置日期分隔符为“-” */
	Date(int ayear = 1990, int amonth = 1, int aday = 1);
	Date(int ayear, int amonth, int aday, char aseparator) : year(ayear), month(amonth), day(aday), separator(aseparator) {
	}
	/* get、set方法 */
	// 设置日期，如果有非法的月或日，将其置为1 
	void setDate(int ayear, int amonth, int aday);
	void setYear(int ayear);
	int getYear() {
		return year;
	};
	void setMonth(int amonth);
	int getMonth() {
		return month;
	};
	void setDay(int aday);
	int getDay() {
		return day;
	}
	void setSeparator(char separator);
	/* 输出函数，请使用setfill(‘0’)和setw(2)，需要包含<iomanip>头文件 */
	void printFullYear();
	// 以YYYY-MM-DD的形式打印，2011-01-08 
	void printStandardYear(); // 以YY-MM-DD的形式打印，比如11-01-08 
	/*  计算函数  */
	// 计算当前日期与参数日期之间相差几个整年，仅考虑参数日期比当前日期晚的情况 
	int fullYearsTo(Date& date);
	/* 计算当前日期与参数日期之间相差多少天（考虑闰年），如果参数日期在当前日期之前，返回负数。 */
	int daysTo(Date& date);
	int getDayOfYear();  //计算当前日期是本年的第几天 
	int getLeftDaysYear(); //计算当前日期距本年结束还有几天，不包括当前日期这天 
	int operator-(Date& date) {
		return daysTo(date);
	}
	/*bool operator>(Date& date) {
		return daysTo(date) > 0;
	}*/
	bool operator<(Date& date) {
		return daysTo(date) < 0;
	}
private:
	int year;
	int month;
	int day;
	char separator;  // 日期分隔符 
	/*声明静态常变量，每月的天数，在.cpp文件中定义并初始化 */
	static const int DAYS_PER_MONTH[12];
	/*根据年和月，判断参数日期是否合法。如果合法，返回day，否则返回-1。*/
	int checkDay(int day);
	bool isLeapyear(int year);//判断参数年是否是闰年。
};

const int Date::DAYS_PER_MONTH[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

Date::Date(int ayear, int amonth, int aday) : year(ayear), month(amonth), day(aday), separator('-') {
}

void Date::setDate(int ayear, int amonth, int aday) {
	year = ayear;
	if (amonth < 1 || amonth > 12) month = 1;
	else month = amonth;
	int monthday[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	if (aday < 1 || aday > monthday[month]) day = 1;
	else day = aday;
}

void Date::setYear(int ayear) {
	year = ayear;
}

void Date::setMonth(int amonth) {
	if (amonth < 1 || amonth > 12) month = 1;
	else month = amonth;
}

void Date::setDay(int aday) {
	if (aday < 1 || aday > 31) day = 1;
	else day = aday;
}

void Date::setSeparator(char aseparator) {
	separator = aseparator;
}

void Date::printFullYear() {
	cout << setfill('0') << year << separator << setw(2) << month << separator << setw(2) << day << ' ';
}

void Date::printStandardYear() {
	cout << (year % 100) << setfill('0') << separator << setw(2) << month << separator << setw(2) << day << endl;
}

int Date::fullYearsTo(Date& date) {
	int dis = date.year - year;
	if (date.month < month || (date.month == month && date.day < day)) dis--;
	return dis;
}

bool Date::isLeapyear(int temyear) {
	if ((temyear % 4 == 0 && temyear % 100) || temyear % 400 == 0) return true;
	else return false;
}

int Date::getDayOfYear() {
	int days = day;
	for (int i = 1; i < month; i++) {
		days += DAYS_PER_MONTH[i - 1];
		if (i == 2 && isLeapyear(year)) days++;
	}
	return days;
}

int Date::getLeftDaysYear() {
	int days = 365 + isLeapyear(year) - getDayOfYear();
	return days;
}

int Date::daysTo(Date& date) {
	int days1 = date.day;//ayear
	int days2 = day;//year
	//int monthday[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	int dis = 0;
	if (date.year != year) {
		if (date.year > year) {
			dis += date.getDayOfYear() + getLeftDaysYear();
			for (int i = year + 1; i < date.year; i++) dis += 365 + isLeapyear(i);
		}
		else {
			dis -= getDayOfYear() + date.getLeftDaysYear();
			for (int i = date.year + 1; i < year; i++) dis -= 365 + isLeapyear(i);
		}
	}
	else {
		dis = date.getDayOfYear() - getDayOfYear();
	}
	/*for (int i = 1; i < date.year; i++) days1 += 365 + isPrime(i);
	for (int i = 1; i < year; i++) days2 += 365 + isPrime(i);
	for (int i = 1; i < date.month; i++) days1 += DAYS_PER_MONTH[i-1];
	for (int i = 1; i < month; i++) days2 += DAYS_PER_MONTH[i - 1];
	int dis = days1 - days2;*/
	return dis;
}

int Date::checkDay(int day) {
	int max_day = DAYS_PER_MONTH[month - 1];
	if (month == 2 && isLeapyear(year)) max_day++;
	if (day < 1 || day > max_day) return -1;
	else return day;
}

bool operator> (Date p1, Date p2) {
	if (p1.getYear() != p2.getYear()) return p1.getYear() > p2.getYear();
	else if (p1.getMonth() != p2.getMonth()) return p1.getMonth() > p2.getMonth();
	else return p1.getDay() > p2.getDay();
} 

void main() {
	Date birthDate(1969, 8, 11);
	birthDate.printFullYear();
	// 打印：1969-08-11 
	birthDate.printStandardYear(); // 打印：69-08-11 
	birthDate.setSeparator('/');
	birthDate.printFullYear(); // 打印：1969/08/11 
	Date today(2010, 4, 15);
	cout << birthDate.fullYearsTo(today) << endl; // 打印：40，满四十岁 
	cout << birthDate - today << endl; // 打印14857 
	// 打印-7254，共和国比我早诞生了7254天 
	Date anotherDay(1949, 10, 1);
	cout << birthDate - anotherDay << endl;
	cout << endl;
	
	if (today > anotherDay) {
		today.printFullYear();
		cout << " is later than ";
		anotherDay.printFullYear();
	}
	else {
		anotherDay.printFullYear();
		cout << " is later than ";
		today.printFullYear();
	}
	cout << endl;
}