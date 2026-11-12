// DeliverLetters.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Letter;
class Postman;
class Recipient;
class PostOffice;

class Sender {
public:
    string sendLetter(Letter& letter, PostOffice& postoffice, string type);
    void pay(PostOffice& postoffice, double postage);

    Sender(string name) : name(name) {}

private:
    string name;
};

class Letter {
public:
	Letter(string address, string content, string senderName, string recipientName) : address(address), content(content), senderName(senderName), recipientName(recipientName) {}

	string getrecipientName() const { return recipientName; }
	string getrecipientName() { return recipientName; }
	string getContent() const { return content; }
private:
    string address;
    string content;
    string senderName;
    string recipientName; // 收信人 
};

class PostOffice {
public:
    double dealService(Letter& letter, string type); // 办理业务 
    void charge(double postage);
    Postman& assignPostman(string type);

	PostOffice(Postman& tom, Postman& jerry) : tom(tom), jerry(jerry) {} // 构造函数，登记在此工作的邮递员
private:
    Postman& tom;
    Postman& jerry;
};

class Postman {
public:
    Postman(string name) : name(name) {}

    void deliverLetter(Letter& letter);
private:
    string name;
};

class Recipient {
public:
    void receiveLetter(Letter& letter);

	Recipient(string name) : name(name) {}
private:
    string name;
};

string Sender::sendLetter(Letter& letter, PostOffice& postoffice, string type) {
    string recipientName = letter.getrecipientName();
    cout << "我要寄信，收信人是 ： " << recipientName << ",选择投递方式是：" << type << endl;
    return type;
}
double PostOffice::dealService(Letter& letter, string type) {
    cout << "收到信件，收信人是：" << letter.getrecipientName() << "，邮费是： ";
    if (type == "surface mail") cout << "1元" << endl;
	else cout << "15元" << endl;
	return (type == "surface mail") ? 1.0 : 15.0;
}

void PostOffice::charge(double postage) {
    cout << "收到邮费" << postage << "元" << endl;
}

void Sender::pay(PostOffice& postoffice, double postage) {
    cout << "支付邮费" << postage << "元" << endl;
    postoffice.charge(postage);
}

Postman& PostOffice::assignPostman(string type) {
    if (type == "surface mail") {
		return tom;
    }
    else {
		return jerry;
    }
}

void Postman::deliverLetter(Letter& letter) {
    cout << "我是邮递员" << name << "，马上投递信件，收信人是：" << letter.getrecipientName() << endl;
}

void Recipient::receiveLetter(Letter& letter) {
    cout << "收到信件，信件的内容是：" << letter.getContent() << endl;
}
int main() {
    Sender zhang("Zhang Haifan");
    // 收信地址，信件内容等 ····· 
    // 收到信件 
    Letter letter("信息学院南楼A310", "Happy birthday, Huiming", "Zhang Haifan", "Wang Huiming");
    Postman tom("Tom");
    Postman jerry("Jerry");
    PostOffice oucBranch(tom, jerry);  // 创建邮局，并登记在此工作的邮递员 
    Recipient wang("Wang Huiming");
    string type = zhang.sendLetter(letter, oucBranch, "surface mail"); // 平邮寄信 
    // string type = zhang.sendLetter(letter, oucBranch, "EMS"); // EMS寄信 
    double postage = oucBranch.dealService(letter, type);  // 邮局办理业务，确定邮费 
    zhang.pay(oucBranch, postage);  // 寄信者付费 
    Postman& postman = oucBranch.assignPostman(type);  // 邮局分配邮递员 
    postman.deliverLetter(letter);  // 邮递员送信 
    wang.receiveLetter(letter);  // 收信人收到信件 
    //......  // 其他代码，完成收尾工作 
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
