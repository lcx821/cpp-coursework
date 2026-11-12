#include <iostream>
#include "UNIVERSITY.h"
#include "STUDENT.h"
using namespace std;

Student::Student(const string name, int age, double GPA, University& school, JobCenter& jobcenter)
	: JobSeeker(name, age, jobcenter), GPA(GPA), school(school) {
	jobcenter.addJobSeeker(this);
}

void Student::replyMessage(const string& message) const {
	if (school.approve(*this)) {
		cout << "我叫" << name << "，我是一名毕业生，我收到了招聘信息：" << message;
		cout << "可以应聘。" << endl;
	} else {
		cout << "我叫" << name << "，我是一名毕业生，我收到了招聘信息：" << message;
		cout << "无法毕业，不能应聘。" << endl;
	}
}