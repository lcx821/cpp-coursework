#pragma once
#include <string>
#include "JOBSEEKER.h"
#include "UNIVERSITY.h"
#include "JOBCENTER.h"
using namespace std;

class University; 
class JobCenter; 

class Student : public JobSeeker { // 应届大学毕业生
public:
    // 在求职中心登记，参数可以随意修改
    Student(const string name, int age, double GPA, University& school, JobCenter& jobcenter);
    virtual void replyMessage(const string& message) const override; // 如果通过学校审核，不管是什么类型的工作，都可以应聘
	double getGPA() const { return GPA; }	
private:
    double GPA;
    University& school;
};

