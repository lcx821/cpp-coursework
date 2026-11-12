// HolidayTravel.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include<iostream>
#include<random>
#include<string>
using namespace std;

enum Destination {
	DomesticShort,
	DomesticLong,
	International
};
string destinationToString(Destination d) {
	if (d == DomesticShort) return "国内短途";
	if (d == DomesticLong) return "国内长途";
	if (d == International) return "国际游";
	return "未知";
}
int getBasePrice(Destination d) {
	if (d == DomesticShort) return 10;
	if (d == DomesticLong) return 100;
	if (d == International) return 500;
	return 0;
}

class Luggage {
private:
	string id;
public:
	Luggage() {
		id = "";
	}
	Luggage(string luggageId) {
		id = luggageId;
	}
	void setId(string luggageId) {
		id = luggageId;
	}
	string getId() const {
		return id;
	}
	void print() const {
		cout << id;
	}
};

class Passenger {
private:
	string name;
	Destination dest;
	Luggage luggages[3];
	int luggageCount;
	bool wantAgency;
	bool inTeam;
public:
	Passenger() {
		name = "";
		dest = DomesticShort;
		luggageCount = 0;
		wantAgency = false;
		inTeam = false;
	}
	Passenger(string passengerName, Destination destination, int count, bool want) {
		name = passengerName;
		dest = destination;
		luggageCount = count;
		wantAgency = want;
		inTeam = false;

		if (luggageCount < 0) luggageCount = 0;
		if (luggageCount > 3) luggageCount = 3;

		generateLuggage();
	}
	void generateLuggage() {
		char ch = name[name.length() - 1];

		for (int i = 0; i < luggageCount; i++) {
			string luggageId = "";
			luggageId += ch;

			if (i + 1 < 10) {
				luggageId += "0";
			}
			luggageId += to_string(i + 1);

			luggages[i].setId(luggageId);
		}
	}

	string getName() const {
		return name;
	}
	Destination getDestination() const {
		return dest;
	}
	int getLuggageCount() const {
		return luggageCount;
	}
	bool getWantAgency() const {
		return wantAgency;
	}
	bool getInTeam() const {
		return inTeam;
	}
	void setInTeam(bool value) {
		inTeam = value;
	}

	int getTotalPrice() const {
		int price = getBasePrice(dest);

		if (dest == International && luggageCount > 2) {
			price += (luggageCount - 2) * 100;
		}
		return price;
	}
	void printInfo() const {
		cout << "我是" << name << ", ";

		if (wantAgency) {
			if (inTeam) {
				cout << "成功报名旅行社, ";
			}
			else {
				cout << "想报名旅行社，但未进团，改为自由行,";
			}
		}
		else {
			cout << "选择自由行";
		}
		cout << ", 目的地是 " << destinationToString(dest)
			<< ", 携带 " << luggageCount << " 件行李";

		if (luggageCount > 0) {
			cout << ", 行李编号是 ";
			for (int i = 0; i < luggageCount; i++) {
				cout << luggages[i].getId();
				if (i != luggageCount - 1) {
					cout << "、";
				}
			}
		}
		cout << ", 需要支付 " << getTotalPrice() << " 元。";
		cout << endl;
	}
};

class Team {
private:
	Destination dest;
	Passenger* members[6];
	int count;
public:
	Team() {
		dest = DomesticShort;
		count = 0;
		for (int i = 0; i < 6; i++) {
			members[i] = nullptr;
		}
	}
	Team(Destination destination) {
		dest = destination;
		count = 0;
		for (int i = 0; i < 6; i++) {
			members[i] = nullptr;
		}
	}
	Destination getDestination() const {
		return dest;
	}
	int getCount() const {
		return count;
	}
	bool isFull() const {
		return count >= 6;
	}
	bool addPassenger(Passenger& p) {
		if (p.getDestination() != dest) {
			return false;
		}
		if (isFull()) {
			return false;
		}
		members[count] = &p;
		count++;
		p.setInTeam(true);
		return true;
	}
	int getTotalTeamPrice() const {
		int sum = 0;
		for (int i = 0; i < count; i++) {
			sum += members[i]->getTotalPrice();
		}
		return sum;
	}
	void printTeamInfo() const {
		cout << "旅行团目的地：" << destinationToString(dest)
			<< "，人数：" << count
			<< "，总费用：" << getTotalTeamPrice() << " 元";

		if (count > 0) {
			cout << ",成员: ";
			for (int i = 0; i < count; i++) {
				cout << members[i]->getName();
				if (i != count - 1) {
					cout << "、";
				}
			}
		}
		cout << endl;
	}
	const Passenger* getMember(int index) const {
		if (index >= 0 && index < count) {
			return members[index];
		}
		return nullptr;
	}
};

class TravelAgency {
private:
	Team teams[5];
	int applicantCount;
public:
	TravelAgency() {
		teams[0] = Team(DomesticShort);
		teams[1] = Team(DomesticShort);
		teams[2] = Team(DomesticLong);
		teams[3] = Team(DomesticLong);
		teams[4] = Team(International);

		applicantCount = 0;
	}
	void enroll(Passenger passengers[], int n) {
		for (int i = 0; i < n; i++) {
			if (!passengers[i].getWantAgency()) {
				continue;
			}
			applicantCount++;
			bool success = false;

			for (int j = 0; j < 5; j++) {
				if (teams[j].addPassenger(passengers[i])) {
					success = true;
					break;
				}
			}
			if (!success) {
				passengers[i].setInTeam(false);
			}
		}
	}
	void printSummary() const {
		cout << "旅行社开始报名。" << endl;
		cout << "旅行社共计安排了 5 个旅行团，共计 "
			<< applicantCount << " 人报名。" << endl;

		for (int i = 0; i < 5; i++) {
			cout << "第 " << i + 1 << " 个团：";
			teams[i].printTeamInfo();
		}
	}
	const Team& getTeam(int index) const {
		return teams[index];
	}
};

class TicketOffice {
private:
	int freeDomesticShortIncome;
	int freeDomesticLongIncome;
	int freeInternationalIncome;

	int groupDomesticShortIncome;
	int groupDomesticLongIncome;
	int groupInternationalIncome;

	string freeDomesticShortNames;
	string freeDomesticLongNames;
	string freeInternationalNames;

	string groupDomesticShortNames;
	string groupDomesticLongNames;
	string groupInternationalNames;

public:
	TicketOffice() {
		freeDomesticShortIncome = 0;
		freeDomesticLongIncome = 0;
		freeInternationalIncome = 0;

		groupDomesticShortIncome = 0;
		groupDomesticLongIncome = 0;
		groupInternationalIncome = 0;

		freeDomesticShortNames = "";
		freeDomesticLongNames = "";
		freeInternationalNames = "";

		groupDomesticShortNames = "";
		groupDomesticLongNames = "";
		groupInternationalNames = "";
	}
	void addName(string& names, const string& name) {
		if (!names.empty()) {
			names += "、";
		}
		names += name;
	}
	void sellSingle(const Passenger& p) {
		int price = p.getTotalPrice();
		Destination d = p.getDestination();

		if (d == DomesticShort) {
			freeDomesticShortIncome += price;
			addName(freeDomesticShortNames, p.getName());
		}
		else if (d == DomesticLong) {
			freeDomesticLongIncome += price;
			addName(freeDomesticLongNames, p.getName());
		}
		else if (d == International) {
			freeInternationalIncome += price;
			addName(freeInternationalNames, p.getName());
		}
	}
	void sellGroup(const Team& team) {
		Destination d = team.getDestination();

		for (int i = 0; i < team.getCount(); i++) {
			const Passenger* p = team.getMember(i);
			int price = p->getTotalPrice();

			if (d == DomesticShort) {
				groupDomesticShortIncome += price;
				addName(groupDomesticShortNames, p->getName());
			}
			else if (d == DomesticLong) {
				groupDomesticLongIncome += price;
				addName(groupDomesticLongNames, p->getName());
			}
			else if (d == International) {
				groupInternationalIncome += price;
				addName(groupInternationalNames, p->getName());
			}
		}
	}
	void processSingles(Passenger passengers[], int n) {
		for (int i = 0; i < n; i++) {
			if (!passengers[i].getInTeam()) {
				sellSingle(passengers[i]);
			}
		}
	}
	void processGroups(const TravelAgency& agency) {
		for (int i = 0; i < 5; i++) {
			sellGroup(agency.getTeam(i));
		}
	}
	void printReport() const {
		cout << "售票处开始售票。" << endl;
		cout << "售票结束，营业额统计信息如下：" << endl;

		cout << "国内短途自由行："
			<< freeDomesticShortIncome << " 元，乘客姓名："
			<< (freeDomesticShortNames.empty() ? "无" : freeDomesticShortNames)
			<< endl;

		cout << "国内长途自由行："
			<< freeDomesticLongIncome << " 元，乘客姓名："
			<< (freeDomesticLongNames.empty() ? "无" : freeDomesticLongNames)
			<< endl;

		cout << "国际游自由行："
			<< freeInternationalIncome << " 元，乘客姓名："
			<< (freeInternationalNames.empty() ? "无" : freeInternationalNames)
			<< endl;

		cout << "国内短途团购："
			<< groupDomesticShortIncome << " 元，乘客姓名："
			<< (groupDomesticShortNames.empty() ? "无" : groupDomesticShortNames)
			<< endl;

		cout << "国内长途团购："
			<< groupDomesticLongIncome << " 元，乘客姓名："
			<< (groupDomesticLongNames.empty() ? "无" : groupDomesticLongNames)
			<< endl;

		cout << "国际游团购："
			<< groupInternationalIncome << " 元，乘客姓名："
			<< (groupInternationalNames.empty() ? "无" : groupInternationalNames)
			<< endl;

		int totalIncome =
			freeDomesticShortIncome + freeDomesticLongIncome + freeInternationalIncome +
			groupDomesticShortIncome + groupDomesticLongIncome + groupInternationalIncome;

		cout << "总营业额：" << totalIncome << " 元" << endl;
	}
};
int main() {
	mt19937 gen(42);

	uniform_int_distribution<> distDest(0, 2);
	uniform_int_distribution<> distLuggage(0, 3);
	uniform_int_distribution<> distAgency(0, 1);

	const int N = 12;
	Passenger passengers[N];

	string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";

	for (int i = 0; i < N; i++) {
		string name = "乘客 ";
		name += chars[i];

		Destination dest = static_cast<Destination>(distDest(gen));
		int luggageCount = distLuggage(gen);
		bool wantAgency = distAgency(gen);

		passengers[i] = Passenger(name, dest, luggageCount, wantAgency);
	}

	cout << "---- 初始乘客信息 ----" << endl;
	for (int i = 0; i < N; i++) {
		passengers[i].printInfo();
	}

	cout << endl;

	TravelAgency agency;
	agency.enroll(passengers, N);

	cout << "---- 旅行社报名结果 ----" << endl;
	agency.printSummary();

	cout << endl;

	cout << "---- 最终乘客信息 ----" << endl;
	for (int i = 0; i < N; i++) {
		passengers[i].printInfo();
	}

	cout << endl;

	TicketOffice office;
	office.processSingles(passengers, N);
	office.processGroups(agency);

	cout << "---- 售票处统计 ----" << endl;
	office.printReport();

	return 0;
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
