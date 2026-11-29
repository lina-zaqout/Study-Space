#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "StudyPlanner.h"
#include "Input.h"

using namespace std;

static const char* DATA_FILE = "studyspace_data.txt";

int StudyPlanner::findSubjectIndex(int id) const {
	for (int i = 0; i < static_cast<int>(subjects.size()); i++) {
		if (subjects[i].id == id) {
			return i;
		}
	}
	return -1;
}

int StudyPlanner::findSessionIndex(int id) const {
	for (int i = 0; i < static_cast<int>(sessions.size()); i++) {
		if (sessions[i].id == id) {
			return i;
		}
	}
	return -1;
}

int StudyPlanner::findTaskIndex(int id) const {
	for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
		if (tasks[i].id == id) {
			return i;
		}
	}
	return -1;
}

bool StudyPlanner::subjectNameExists(const string& name, int ignoreId) const {
	for (const Subject& subject : subjects) {
		if (subject.id != ignoreId && subject.name == name) {
			return true;
		}
	}
	return false;
}

string StudyPlanner::subjectName(int id) const {
	int index = findSubjectIndex(id);
	return index == -1 ? "Unknown subject" : subjects[index].name;
}

void StudyPlanner::printSubjectList() const {
	cout << "\nAvailable subjects:\n";
	for (const Subject& subject : subjects) {
		cout << subject.id << ". " << subject.name << '\n';
	}
}

void StudyPlanner::addSubject() {
	Subject newSubject;

	cout << "\n===== ADD NEW SUBJECT =====\n";

	newSubject.name = readLine("Subject name: ");
	if (newSubject.name.empty()) {
		cout << "Subject name cannot be empty.\n";
		return;
	}
	if (subjectNameExists(newSubject.name)) {
		cout << "This subject already exists.\n";
		return;
	}

	newSubject.description = readLine("Description: ");

	newSubject.id = nextSubjectId++;
	subjects.push_back(newSubject);

	cout << "\nSubject added successfully!\n";
}

void StudyPlanner::viewSubjects() const {
	cout << "\n===== MY SUBJECTS =====\n";

	if (subjects.empty()) {
		cout << "No subjects available.\n";
		return;
	}

	for (const Subject& subject : subjects) {
		cout << "\nID: " << subject.id << '\n';
		cout << "Name: " << subject.name << '\n';
		cout << "Description: " << subject.description << '\n';
		cout << "\n----------------------------------------\n";
	}
}

void StudyPlanner::editSubject() {
	if (subjects.empty()) {
		cout << "\nNo subjects to edit.\n";
		return;
	}

	int id = readInt("\nEnter subject ID to edit: ", 1, 1000000);
	int index = findSubjectIndex(id);
	if (index == -1) {
		cout << "Subject not found.\n";
		return;
	}

	Subject& subject = subjects[index];
	cout << "(Press Enter to keep the current value)\n";

	string name = readLine("New subject name [" + subject.name + "]: ");
	if (!name.empty()) {
		if (subjectNameExists(name, subject.id)) {
			cout << "Another subject already uses that name.\n";
			return;
		}
		subject.name = name;
	}

	string description = readLine("New description [" + subject.description + "]: ");
	if (!description.empty()) {
		subject.description = description;
	}

	cout << "\nSubject updated successfully!\n";
}

void StudyPlanner::deleteSubject() {
	if (subjects.empty()) {
		cout << "\nNo subjects to delete.\n";
		return;
	}

	int id = readInt("\nEnter subject ID to delete: ", 1, 1000000);
	int index = findSubjectIndex(id);
	if (index == -1) {
		cout << "Subject not found.\n";
		return;
	}

	for (const StudySession& session : sessions) {
		if (session.subjectId == id) {
			cout << "Subject has existing study sessions.\n";
			return;
		}
	}
	for (const Task& task : tasks) {
		if (task.subjectId == id) {
			cout << "Subject has existing tasks.\n";
			return;
		}
	}

	subjects.erase(subjects.begin() + index);
	cout << "Subject deleted successfully!\n";
}

void StudyPlanner::addSession() {
	StudySession newSession;

	cout << "\n===== SCHEDULE STUDY SESSION =====\n";

	if (subjects.empty()) {
		cout << "Please add a subject before scheduling a session.\n";
		return;
	}

	printSubjectList();
	newSession.subjectId = readInt("\nEnter subject ID: ", 1, 1000000);
	if (findSubjectIndex(newSession.subjectId) == -1) {
		cout << "Invalid subject ID.\n";
		return;
	}

	newSession.title = readLine("Session title: ");
	if (newSession.title.empty()) {
		cout << "Session title cannot be empty.\n";
		return;
	}

	newSession.date = readDate("Date (DD/MM/YYYY): ");
	newSession.duration = readInt("Duration in minutes: ", 1, 1440);

	newSession.id = nextSessionId++;
	newSession.completed = false;
	sessions.push_back(newSession);

	cout << "\nStudy session scheduled successfully!\n";
}

void StudyPlanner::viewSessions() const {
	cout << "\n===== MY STUDY SESSIONS =====\n";

	if (sessions.empty()) {
		cout << "No study sessions available.\n";
		return;
	}

	for (const StudySession& session : sessions) {
		cout << "\nSession ID: " << session.id << '\n';
		cout << "Subject: " << subjectName(session.subjectId) << '\n';
		cout << "Title: " << session.title << '\n';
		cout << "Date: " << session.date << '\n';
		cout << "Duration: " << session.duration << " minutes\n";
		cout << "Status: " << (session.completed ? "Completed" : "Pending") << '\n';
		cout << "\n----------------------------------------\n";
	}
}

void StudyPlanner::editSession() {
	if (sessions.empty()) {
		cout << "\nNo study sessions to edit.\n";
		return;
	}

	int id = readInt("\nEnter session ID to edit: ", 1, 1000000);
	int index = findSessionIndex(id);
	if (index == -1) {
		cout << "Session not found.\n";
		return;
	}

	StudySession& session = sessions[index];
	cout << "(Press Enter to keep the current value)\n";

	string title = readLine("New session title [" + session.title + "]: ");
	if (!title.empty()) {
		session.title = title;
	}

	while (true) {
		string date = readLine("New date [" + session.date + "]: ");
		if (date.empty()) {
			break;
		}
		if (isValidDate(date)) {
			session.date = date;
			break;
		}
		cout << "Invalid date. Use DD/MM/YYYY.\n";
	}

	string duration = readLine("New duration in minutes [" + to_string(session.duration) + "]: ");
	if (!duration.empty()) {
		istringstream stream(duration);
		int value;
		char extra;
		if ((stream >> value) && !(stream >> extra) && value > 0 && value <= 1440) {
			session.duration = value;
		} else {
			cout << "Invalid duration, keeping the old one.\n";
		}
	}

	cout << "\nSession updated successfully!\n";
}

void StudyPlanner::deleteSession() {
	if (sessions.empty()) {
		cout << "\nNo study sessions to delete.\n";
		return;
	}

	int id = readInt("\nEnter session ID to delete: ", 1, 1000000);
	int index = findSessionIndex(id);
	if (index == -1) {
		cout << "Session not found.\n";
		return;
	}

	sessions.erase(sessions.begin() + index);
	cout << "Session deleted successfully!\n";
}

void StudyPlanner::completeSession() {
	if (sessions.empty()) {
		cout << "\nNo study sessions available.\n";
		return;
	}

	int id = readInt("\nEnter session ID to complete: ", 1, 1000000);
	int index = findSessionIndex(id);
	if (index == -1) {
		cout << "Session not found.\n";
		return;
	}

	if (sessions[index].completed) {
		cout << "That session is already completed.\n";
		return;
	}

	sessions[index].completed = true;
	cout << "\nSession marked as completed!\n";
}

void StudyPlanner::addTask() {
	Task newTask;

	cout << "\n===== ADD NEW TASK =====\n";

	if (subjects.empty()) {
		cout << "Please add a subject before adding a task.\n";
		return;
	}

	printSubjectList();
	newTask.subjectId = readInt("\nEnter subject ID: ", 1, 1000000);
	if (findSubjectIndex(newTask.subjectId) == -1) {
		cout << "Invalid subject ID.\n";
		return;
	}

	newTask.title = readLine("Task title: ");
	if (newTask.title.empty()) {
		cout << "Task title cannot be empty.\n";
		return;
	}

	newTask.deadline = readDate("Deadline (DD/MM/YYYY): ");
	newTask.priority = readPriority();

	newTask.id = nextTaskId++;
	newTask.completed = false;
	tasks.push_back(newTask);

	cout << "\nTask added successfully!\n";
}

void StudyPlanner::viewTasks() const {
	cout << "\n===== MY TASKS =====\n";

	if (tasks.empty()) {
		cout << "No tasks available.\n";
		return;
	}

	for (const Task& task : tasks) {
		cout << "\nTask ID: " << task.id << '\n';
		cout << "Subject: " << subjectName(task.subjectId) << '\n';
		cout << "Title: " << task.title << '\n';
		cout << "Deadline: " << task.deadline << '\n';
		cout << "Priority: " << task.priority << '\n';
		cout << "Status: " << (task.completed ? "Completed" : "Pending") << '\n';
		cout << "\n----------------------------------------\n";
	}
}

void StudyPlanner::editTask() {
	if (tasks.empty()) {
		cout << "\nNo tasks to edit.\n";
		return;
	}

	int id = readInt("\nEnter task ID to edit: ", 1, 1000000);
	int index = findTaskIndex(id);
	if (index == -1) {
		cout << "Task not found.\n";
		return;
	}

	Task& task = tasks[index];
	cout << "(Press Enter to keep the current value)\n";

	string title = readLine("New task title [" + task.title + "]: ");
	if (!title.empty()) {
		task.title = title;
	}

	while (true) {
		string deadline = readLine("New deadline [" + task.deadline + "]: ");
		if (deadline.empty()) {
			break;
		}
		if (isValidDate(deadline)) {
			task.deadline = deadline;
			break;
		}
		cout << "Invalid date. Use DD/MM/YYYY.\n";
	}

	string change = readLine("Change priority (currently " + task.priority + ")? (y/n): ");
	if (change == "y" || change == "Y") {
		task.priority = readPriority();
	}

	cout << "\nTask updated successfully!\n";
}

void StudyPlanner::deleteTask() {
	if (tasks.empty()) {
		cout << "\nNo tasks to delete.\n";
		return;
	}

	int id = readInt("\nEnter task ID to delete: ", 1, 1000000);
	int index = findTaskIndex(id);
	if (index == -1) {
		cout << "Task not found.\n";
		return;
	}

	tasks.erase(tasks.begin() + index);
	cout << "Task deleted successfully!\n";
}

void StudyPlanner::completeTask() {
	if (tasks.empty()) {
		cout << "\nNo tasks available.\n";
		return;
	}

	int id = readInt("\nEnter task ID to complete: ", 1, 1000000);
	int index = findTaskIndex(id);
	if (index == -1) {
		cout << "Task not found.\n";
		return;
	}

	if (tasks[index].completed) {
		cout << "That task is already completed.\n";
		return;
	}

	tasks[index].completed = true;
	cout << "\nTask marked as completed!\n";
}

void StudyPlanner::showDashboard() const {
	cout << "\n===== DASHBOARD =====\n";

	int pendingSessions = 0;
	int pendingTasks = 0;
	for (const StudySession& session : sessions) {
		if (!session.completed) {
			pendingSessions++;
		}
	}
	for (const Task& task : tasks) {
		if (!task.completed) {
			pendingTasks++;
		}
	}

	cout << "\nSubjects: " << subjects.size() << '\n';
	cout << "Pending study sessions: " << pendingSessions << '\n';
	cout << "Pending tasks: " << pendingTasks << '\n';

	cout << "\n-- Pending study sessions --\n";
	if (pendingSessions == 0) {
		cout << "Nothing scheduled. Time to plan one!\n";
	}
	for (const StudySession& session : sessions) {
		if (!session.completed) {
			cout << "  #" << session.id << "  " << session.date << "  "
				<< subjectName(session.subjectId) << " - " << session.title
				<< " (" << session.duration << " min)\n";
		}
	}

	cout << "\n-- Pending tasks --\n";
	if (pendingTasks == 0) {
		cout << "All caught up!\n";
	}
	for (const Task& task : tasks) {
		if (!task.completed) {
			cout << "  #" << task.id << "  due " << task.deadline << "  ["
				<< task.priority << "]  " << subjectName(task.subjectId)
				<< " - " << task.title << '\n';
		}
	}
}

void StudyPlanner::showStatistics() const {
	cout << "\n===== STATISTICS =====\n";

	if (sessions.empty() && tasks.empty()) {
		cout << "No data yet. Add sessions or tasks first.\n";
		return;
	}

	int completedSessions = 0;
	int minutesStudied = 0;
	for (const StudySession& session : sessions) {
		if (session.completed) {
			completedSessions++;
			minutesStudied += session.duration;
		}
	}

	int completedTasks = 0;
	for (const Task& task : tasks) {
		if (task.completed) {
			completedTasks++;
		}
	}

	int sessionTotal = static_cast<int>(sessions.size());
	int taskTotal = static_cast<int>(tasks.size());

	cout << "\nSessions completed: " << completedSessions << " / " << sessionTotal;
	if (sessionTotal > 0) {
		cout << " (" << completedSessions * 100 / sessionTotal << "%)";
	}
	cout << "\nTasks completed: " << completedTasks << " / " << taskTotal;
	if (taskTotal > 0) {
		cout << " (" << completedTasks * 100 / taskTotal << "%)";
	}

	cout << "\nTotal time studied: " << minutesStudied / 60 << " h "
		<< minutesStudied % 60 << " min\n";

	cout << "\n-- Time studied per subject --\n";
	for (const Subject& subject : subjects) {
		int minutes = 0;
		for (const StudySession& session : sessions) {
			if (session.completed && session.subjectId == subject.id) {
				minutes += session.duration;
			}
		}
		cout << "  " << subject.name << ": " << minutes << " min\n";
	}
}

void StudyPlanner::saveData() const {
	ofstream file(DATA_FILE);
	if (!file) {
		cout << "Warning: could not save data.\n";
		return;
	}

	for (const Subject& s : subjects) {
		file << "S|" << s.id << '|' << s.name << '|' << s.description << '\n';
	}
	for (const StudySession& s : sessions) {
		file << "E|" << s.id << '|' << s.subjectId << '|' << s.title << '|' << s.date
			<< '|' << s.duration << '|' << s.completed << '\n';
	}
	for (const Task& t : tasks) {
		file << "T|" << t.id << '|' << t.subjectId << '|' << t.title << '|' << t.deadline
			<< '|' << t.priority << '|' << t.completed << '\n';
	}
}

void StudyPlanner::loadData() {
	ifstream file(DATA_FILE);
	if (!file) {
		return;
	}

	subjects.clear();
	sessions.clear();
	tasks.clear();

	string line;
	while (getline(file, line)) {
		vector<string> parts;
		string field;
		istringstream stream(line);
		while (getline(stream, field, '|')) {
			parts.push_back(field);
		}
		if (parts.empty()) {
			continue;
		}

		try {
			if (parts[0] == "S" && parts.size() == 4) {
				Subject s;
				s.id = stoi(parts[1]);
				s.name = parts[2];
				s.description = parts[3];
				subjects.push_back(s);
			} else if (parts[0] == "E" && parts.size() == 7) {
				StudySession s;
				s.id = stoi(parts[1]);
				s.subjectId = stoi(parts[2]);
				s.title = parts[3];
				s.date = parts[4];
				s.duration = stoi(parts[5]);
				s.completed = (parts[6] == "1");
				sessions.push_back(s);
			} else if (parts[0] == "T" && parts.size() == 7) {
				Task t;
				t.id = stoi(parts[1]);
				t.subjectId = stoi(parts[2]);
				t.title = parts[3];
				t.deadline = parts[4];
				t.priority = parts[5];
				t.completed = (parts[6] == "1");
				tasks.push_back(t);
			}
		} catch (...) {
		}
	}

	for (const Subject& s : subjects) {
		if (s.id >= nextSubjectId) {
			nextSubjectId = s.id + 1;
		}
	}
	for (const StudySession& s : sessions) {
		if (s.id >= nextSessionId) {
			nextSessionId = s.id + 1;
		}
	}
	for (const Task& t : tasks) {
		if (t.id >= nextTaskId) {
			nextTaskId = t.id + 1;
		}
	}
}
