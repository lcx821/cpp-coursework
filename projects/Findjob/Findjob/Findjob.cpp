#include <iostream>
#include "JOBCENTER.h"
#include "STUDENT.h"
#include "EXPERIENCED.h"
#include "UNIVERSITY.h"
#include <string>
using namespace std;


int main() {
    JobCenter jobCenter(2);				// 创建“求职中心”，Array数组的初始大小是2
    University ouc("中国海洋大学");

    // 创建求职者，并在求职中心登记
    Student zhang("小张", 22, 3.3, ouc, jobCenter);
    Experienced wang("小王", 30, jobCenter);
    Student li("小李", 21, 2.4, ouc, jobCenter);

    // 求职中心发布职位需求信息，并通知全体求职者
    jobCenter.postMessage("腾辉公司需要10名C++程序员。");
    jobCenter.notifyJobSeekers();
    cout << endl;

    jobCenter.postMessage("海景公司需要8名动画设计师。");
    jobCenter.notifyJobSeekers();
    cout << endl;

    jobCenter.postMessage("仁海公司需要9名电工。");
    jobCenter.notifyJobSeekers();
    cout << endl;

    //......  // 其他代码，完成收尾工作
}
