#include <iostream>
#include "UNIVERSITY.h"
using namespace std;

bool University::approve(const Student& student) {
	return student.getGPA() >= 2.5;
}