#ifndef INPUT_H
#define INPUT_H

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

inline string trim(const string& text) {
	const string spaces = " \t\r\n";
	string::size_type start = text.find_first_not_of(spaces);
	if (start == string::npos) {
		return "";
	}
	string::size_type end = text.find_last_not_of(spaces);
	return text.substr(start, end - start + 1);
}

inline string readLine(const string& prompt) {
	string line;
	cout << prompt;
	getline(cin, line);
	line = trim(line);
	for (string::size_type i = 0; i < line.size(); i++) {
		if (line[i] == '|') {
			line[i] = '/';
		}
	}
	return line;
}

inline int readInt(const string& prompt, int low, int high) {
	while (true) {
		string line = readLine(prompt);
		if (!cin) {
			return low;
		}

		istringstream stream(line);
		int value;
		char extra;
		if ((stream >> value) && !(stream >> extra) && value >= low && value <= high) {
			return value;
		}
		cout << "Please enter a whole number from " << low << " to " << high << ".\n";
	}
}

inline bool isLeapYear(int year) {
	return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

inline bool isValidDate(const string& date) {
	if (date.size() != 10 || date[2] != '/' || date[5] != '/') {
		return false;
	}
	for (int i = 0; i < 10; i++) {
		if (i != 2 && i != 5 && (date[i] < '0' || date[i] > '9')) {
			return false;
		}
	}

	int day = (date[0] - '0') * 10 + (date[1] - '0');
	int month = (date[3] - '0') * 10 + (date[4] - '0');
	int year = stoi(date.substr(6, 4));

	if (month < 1 || month > 12 || day < 1 || year < 1) {
		return false;
	}

	int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int maxDay = daysInMonth[month - 1];
	if (month == 2 && isLeapYear(year)) {
		maxDay = 29;
	}
	return day <= maxDay;
}

inline string readDate(const string& prompt) {
	while (true) {
		string date = readLine(prompt);
		if (!cin || isValidDate(date)) {
			return date;
		}
		cout << "Invalid date. Use DD/MM/YYYY, for example 05/12/2026.\n";
	}
}

inline string readPriority() {
	cout << "Priority: 1. High  2. Medium  3. Low\n";
	int choice = readInt("Choose priority: ", 1, 3);
	if (choice == 1) {
		return "High";
	}
	if (choice == 2) {
		return "Medium";
	}
	return "Low";
}

#endif
