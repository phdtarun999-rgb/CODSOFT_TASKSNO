#include <iostream>
#include <vector>
#include <string>

using namespace std;


struct Task {
    string description;
    bool completed;
};


void addTask(vector<Task>& tasks) {
    Task newTask;

    cout << "\nEnter task: ";
    cin.ignore();
    getline(cin, newTask.description);

    newTask.completed = false;

    tasks.push_back(newTask);

    cout << "Task added successfully!\n";
}


void viewTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNo tasks available.\n";
        return;
    }

    cout << "\n===== TO-DO LIST =====\n";

    for (int i = 0; i < tasks.size(); i++) {
        cout << i + 1 << ". "
             << tasks[i].description
             << " ["
             << (tasks[i].completed ? "Completed" : "Pending")
             << "]\n";
    }
}

void markCompleted(vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNo tasks available.\n";
        return;
    }

    viewTasks(tasks);

    int taskNumber;

    cout << "\nEnter task number to mark as completed: ";
    cin >> taskNumber;

    if (taskNumber >= 1 && taskNumber <= tasks.size()) {
        tasks[taskNumber - 1].completed = true;
        cout << "Task marked as completed!\n";
    } else {
        cout << "Invalid task number!\n";
    }
}

void removeTask(vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNo tasks available.\n";
        return;
    }

    viewTasks(tasks);

    int taskNumber;

    cout << "\nEnter task number to remove: ";
    cin >> taskNumber;

    if (taskNumber >= 1 && taskNumber <= tasks.size()) {
        tasks.erase(tasks.begin() + taskNumber - 1);
        cout << "Task removed successfully!\n";
    } else {
        cout << "Invalid task number!\n";
    }
}

int main() {
    vector<Task> tasks;
    int choice;

    do {
        cout << "\n============================\n";
        cout << "       TO-DO LIST MANAGER\n";
        cout << "============================\n";

        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Mark Task as Completed\n";
        cout << "4. Remove Task\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addTask(tasks);
            break;

        case 2:
            viewTasks(tasks);
            break;

        case 3:
            markCompleted(tasks);
            break;

        case 4:
            removeTask(tasks);
            break;

        case 5:
            cout << "\nThank you for using To-Do List Manager!\n";
            break;

        default:
            cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}