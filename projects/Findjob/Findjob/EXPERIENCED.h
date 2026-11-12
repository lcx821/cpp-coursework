#pragma once
#include "JOBSEEKER.h"
#include "JOBCENTER.h"
#include <string>
using namespace std;

class JobCenter;

class Experienced : public JobSeeker { // 有工作经验的求职者
public:
    Experienced(const string name, int age, JobCenter& jobcenter);
    virtual void replyMessage(const string& message) const override;					// 如果是程序员的工作，就应聘
};

