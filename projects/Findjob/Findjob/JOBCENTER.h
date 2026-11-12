#pragma once
#include <string>
#include "Array.h"
#include "JOBSEEKER.h"
using namespace std;

class JobSeeker;

class JobCenter {  // 求职中心
public:				// 其他函数，根据需要扩展
    JobCenter(int firstsize);
    void addJobSeeker(JobSeeker* pJobSeeker);			// 添加求职者
    void postMessage(const string message);				// 发布职位需求信息
    void notifyJobSeekers();		// 通知所有的求职者，让他们接收职位需求信息
	~JobCenter() { cout << "求职中心关闭了" << endl; }
private:
    string message;		// 职位需求信息
    int firstsize;
    int numJobSeekers;		// 当前求职者的数量
	Array<JobSeeker*> jobSeekers;
    //······;	// 必须使用课本第9章介绍的Array类模板保存求职者。Array.h文件在附件中。
};
