#ifndef TASK_H
#define TASK_H

#include <string>

using namespace std;

struct Task {
	int id;
	int subjectId;
	string title;
	string deadline;
	string priority;
	bool completed;
};

#endif
