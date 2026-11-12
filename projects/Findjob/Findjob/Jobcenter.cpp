#include <iostream>
#include <string>
#include "JOBCENTER.h"
#include "EXPERIENCED.h"
#include "STUDENT.h"
using namespace std;

JobCenter::JobCenter(int firstsize) : firstsize(firstsize), numJobSeekers(0), jobSeekers(firstsize), message("") {
	cout << "求职中心成立了" << endl;
	cout << endl;
}

void JobCenter::addJobSeeker(JobSeeker* pJobSeeker) {
	if (numJobSeekers >= jobSeekers.getSize()) {
		jobSeekers.resize(jobSeekers.getSize() + 1); 
	}
	jobSeekers[numJobSeekers++] = pJobSeeker;
}

void JobCenter::postMessage(const string message) {
	this->message = message;
	cout << "发布招聘信息：" << message << endl;
	cout << endl;
}

void JobCenter::notifyJobSeekers() {
	cout << "通知所有求职者..." << endl;
	for (int i = 0; i < numJobSeekers; ++i) {
		jobSeekers[i]->replyMessage(message);
	}
}