#include <iostream>
#include <string>
#include "EXPERIENCED.h"

class JobCenter;

Experienced::Experienced(const string name, int age, JobCenter& jobcenter)
	: JobSeeker(name, age, jobcenter) {
	jobcenter.addJobSeeker(this);
}

void Experienced::replyMessage(const string& message) const {
	cout << "我叫" << name << "，我有工作经验，待遇要好。我收到了招聘信息：" << message;
	if (message.find("程序员") != string::npos) {
		cout << "可以应聘。" << endl;
	} else {
		cout << "工作不合适，不应聘。" << endl;
	}
}