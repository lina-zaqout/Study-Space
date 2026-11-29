#ifndef STUDY_SESSION_H
#define STUDY_SESSION_H

#include <string>

using namespace std;

struct StudySession {
	int id;
	int subjectId;
	string title;
	string date;
	int duration;
	bool completed;
};

#endif
