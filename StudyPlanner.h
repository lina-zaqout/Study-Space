#ifndef STUDY_PLANNER_H
#define STUDY_PLANNER_H

#include <string>
#include <vector>
#include "Subject.h"
#include "StudySession.h"
#include "Task.h"

using namespace std;

class StudyPlanner {

private:
	vector<Subject> subjects;
	vector<StudySession> sessions;
	vector<Task> tasks;

	int nextSubjectId = 1;
	int nextSessionId = 1;
	int nextTaskId = 1;

	int findSubjectIndex(int id) const;
	int findSessionIndex(int id) const;
	int findTaskIndex(int id) const;
	bool subjectNameExists(const string& name, int ignoreId = 0) const;
	string subjectName(int id) const;
	void printSubjectList() const;

public:
	void addSubject();
	void viewSubjects() const;
	void editSubject();
	void deleteSubject();

	void addSession();
	void viewSessions() const;
	void editSession();
	void deleteSession();
	void completeSession();

	void addTask();
	void viewTasks() const;
	void editTask();
	void deleteTask();
	void completeTask();

	void showDashboard() const;
	void showStatistics() const;

	void saveData() const;
	void loadData();
};

#endif
