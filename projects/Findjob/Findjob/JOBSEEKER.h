#pragma once
#include <string>
#include "JOBCENTER.h"
using namespace std;

class JobCenter;  

class JobSeeker {  // 求职者基类
public:
    JobSeeker(const string name, int age, JobCenter& jobcenter) : name(name), age(age), jobcenter(jobcenter) {}
    virtual void replyMessage(const string& message) const = 0; 	// 接收职位需求信息
protected:
    string name;		//名字
    int age;			//年龄
    JobCenter& jobcenter;
};
