#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Date {
public:
	/* 默认构造函数，以fullyear的形式给出年月日，默认值为1990年1月1日，同时设置日期分隔符为“-” */
	Date(int ayear = 1990, int amonth = 1, int aday = 1);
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
	void printFullYear() ;
	// 以YYYY-MM-DD的形式打印，2011-01-08 
	void printStandardYear(); // 以YY-MM-DD的形式打印，比如11-01-08 
	/*  计算函数  */
	// 计算当前日期与参数日期之间相差几个整年，仅考虑参数日期比当前日期晚的情况 
	int fullYearsTo(Date& date);
	/* 计算当前日期与参数日期之间相差多少天（考虑闰年），如果参数日期在当前日期之前，返回负数。 */
	int daysTo(Date& date) ;
	int getDayOfYear() ;  //计算当前日期是本年的第几天 
	int getLeftDaysYear() ; //计算当前日期距本年结束还有几天，不包括当前日期这天 
	int operator-(Date& date) {
		return daysTo(date);
	}
	bool operator>(Date& date) const {
		if(year > date.year) return true;
		else if(year == date.year && month > date.month) return true;
		else if(year == date.year && month == date.month && day > date.day) return true;
		else return false;
	}
	bool operator<(Date& date) const {
		if(year < date.year) return true;
		else if(year == date.year && month < date.month) return true;
		else if(year == date.year && month == date.month && day < date.day) return true;
		else return false;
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

void Date::printFullYear()  {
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

class Employee {
public:
	//构造函数，使用“初始化列表”初始化数据成员 
	Employee(string, string, Date&, Date&);
	//打印员工的信息。调用Date类的print函数，打印员工的生日和雇佣日期。 
	void print() ;
	//计算员工在参数指定的日期时，满多少岁。请使用Date类的fullYearsTo函数 
	int getAge(Date& date);
	//计算该员工在参数指定的日期时，工作满了多少年。 
	int getYearsWorked(Date& date);
	//计算该员工在参数指定的日期时，工作了多少天。使用Date类的daysTo函数。 
	int getDaysWorked(Date& date);
	Date getHireDate() const {
		return hireDate;
	}
	~Employee();   //析构函数 
private:
	string firstName;
	string lastName;
	Date birthDate;	//内嵌对象，出生日期
	Date hireDate;	//内嵌对象，雇用日期
};

Employee::Employee(string firstName, string lastName, Date& birthDate, Date& hireDate) : firstName(firstName), lastName(lastName), birthDate(birthDate), hireDate(hireDate) {
}

void Employee::print() {
	cout << lastName << ", " << firstName << " Hired :";
	hireDate.printFullYear();
	cout << "Birthday :";
	birthDate.printFullYear();
	cout << endl;
	return;
}

int Employee::getAge(Date& date) {
	return birthDate.fullYearsTo(date);
}

int Employee::getYearsWorked(Date& date) {
	return hireDate.fullYearsTo(date);
}

int Employee::getDaysWorked(Date& date) {
	return hireDate - date;
}

/*
*参数employees[]是雇员对象的数组；n是雇员对象数组的元素个数
*返回值：工作年限最长的雇员对象的引用
*/
static const Employee& getMostLoyalEmployee(const Employee employees[], int n) {
	const Employee* mostLoyal = &employees[0];
	for (int i = 1; i < n; i++) {
		Date hireDate1 = mostLoyal->getHireDate();
		Date hireDate2 = employees[i].getHireDate();
		if (hireDate2 < hireDate1) {
			mostLoyal = &employees[i];
		}
	}
	return *mostLoyal;
}

Employee::~Employee() {
}

void main() {
	Date today(2025, 5, 26);

	Date birth1(1980, 1, 15), hire1(2000, 6, 1);
	Date birth2(1985, 3, 22), hire2(2005, 8, 15);
	Date birth3(1975, 11, 5), hire3(1998, 3, 10);
	Date birth4(1990, 7, 30), hire4(2010, 1, 20);
	Date birth5(1988, 9, 12), hire5(2008, 11, 5);

	Employee emp1("John", "Doe", birth1, hire1);
	Employee emp2("Jane", "Smith", birth2, hire2);
	Employee emp3("Bob", "Johnson", birth3, hire3);
	Employee emp4("Alice", "Williams", birth4, hire4);
	Employee emp5("Charlie", "Brown", birth5, hire5);

	const Employee employees[5] = { emp1, emp2, emp3, emp4, emp5 };

	const Employee& mostLoyal = getMostLoyalEmployee(employees, 5);
	Employee mostWorker = mostLoyal;
	cout << "工作年限最长的员工信息：" << endl;
	mostWorker.print();
	
	int daysWorked = mostWorker.getDaysWorked(today);
	cout << "该员工已工作：" << daysWorked << " 天" << endl;

}