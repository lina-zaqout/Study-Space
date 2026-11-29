#include <iostream>
#include "StudyPlanner.h"
#include "Input.h"

using namespace std;

static void showMenu() {
	cout << "\n==========================================\n";
	cout << "             STUDYSPACE MENU              \n";
	cout << "==========================================\n";

	cout << "\n--- SUBJECT MANAGEMENT ---\n";
	cout << "1. Add Subject\n";
	cout << "2. View Subjects\n";
	cout << "3. Edit Subject\n";
	cout << "4. Delete Subject\n";

	cout << "\n--- STUDY SESSION MANAGEMENT ---\n";
	cout << "5. Schedule Study Session\n";
	cout << "6. View Study Sessions\n";
	cout << "7. Edit Study Session\n";
	cout << "8. Delete Study Session\n";
	cout << "9. Complete Study Session\n";

	cout << "\n--- TASK MANAGEMENT ---\n";
	cout << "10. Add Task\n";
	cout << "11. View Tasks\n";
	cout << "12. Edit Task\n";
	cout << "13. Delete Task\n";
	cout << "14. Complete Task\n";

	cout << "\n--- OVERVIEW ---\n";
	cout << "15. Dashboard\n";
	cout << "16. Statistics\n";

	cout << "\n0. Save and Exit\n";
}

int main() {
	StudyPlanner planner;
	planner.loadData();

	int choice;

	do {
		showMenu();
		choice = readInt("\nChoose an option: ", 0, 16);

		switch (choice) {
		case 1:  planner.addSubject(); break;
		case 2:  planner.viewSubjects(); break;
		case 3:  planner.editSubject(); break;
		case 4:  planner.deleteSubject(); break;
		case 5:  planner.addSession(); break;
		case 6:  planner.viewSessions(); break;
		case 7:  planner.editSession(); break;
		case 8:  planner.deleteSession(); break;
		case 9:  planner.completeSession(); break;
		case 10: planner.addTask(); break;
		case 11: planner.viewTasks(); break;
		case 12: planner.editTask(); break;
		case 13: planner.deleteTask(); break;
		case 14: planner.completeTask(); break;
		case 15: planner.showDashboard(); break;
		case 16: planner.showStatistics(); break;
		case 0:
			planner.saveData();
			cout << "\nData saved. Thank you for using StudySpace!\n";
			break;
		}

		if (choice != 0) {
			planner.saveData();
		}

	} while (choice != 0);

	return 0;
}
