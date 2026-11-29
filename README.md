# StudySpace

A simple study planner for the terminal, written in plain C++.

```
==========================================
             STUDYSPACE MENU
==========================================

--- SUBJECT MANAGEMENT ---
1. Add Subject
2. View Subjects
3. Edit Subject
4. Delete Subject

--- STUDY SESSION MANAGEMENT ---
5. Schedule Study Session
6. View Study Sessions
7. Edit Study Session
8. Delete Study Session
9. Complete Study Session

--- TASK MANAGEMENT ---
10. Add Task
11. View Tasks
12. Edit Task
13. Delete Task
14. Complete Task

--- OVERVIEW ---
15. Dashboard
16. Statistics

0. Save and Exit
```

## Features

- Subjects, study sessions and tasks, each with add, view, edit and delete
- Tasks have a deadline and a priority (High, Medium or Low)
- Mark sessions and tasks as completed
- Dashboard of everything still pending
- Statistics: completion percentages and study time per subject
- Data is saved automatically to `studyspace_data.txt` and loaded on start
- Plain ASCII output, works in any terminal
- Letters, out-of-range numbers and impossible dates (like 31/02/2026) show a message and let you try again
- A subject that still has sessions or tasks cannot be deleted

## Build and run

Requires any C++ compiler (g++, clang++, or MSVC).

```bash
g++ -o studyspace main.cpp StudyPlanner.cpp
./studyspace
```

On Windows: `studyspace.exe`.

## How to use

1. Add a subject first (option 1). Sessions and tasks belong to a subject.
2. Type the number of a menu option and press Enter.
3. Dates are written as `DD/MM/YYYY`, for example `05/12/2026`.
4. When editing, press Enter on a field to keep its current value.
5. Choose `0` to save and exit. Your data is also saved after every action.

## Project files

| File | Purpose |
|------|---------|
| `main.cpp` | Menu and program loop |
| `StudyPlanner.h`, `StudyPlanner.cpp` | Subjects, sessions, tasks, statistics and saving |
| `Subject.h`, `StudySession.h`, `Task.h` | What a subject, a study session and a task contain |
| `Input.h` | Safe input and date checking |

## License

Released under the [MIT License](LICENSE).
