#pragma once
#include <string>
#include "STUDENT.h"
using namespace std;

class Student; 

class University { // 应届大学毕业生所在的大学
public:
    University(const string name) : name(name) {}
    bool approve(const Student& student);// 学校审核应届大学生是否能够按时毕业。自己定义
private:
    string name;		// 学校名称
};
