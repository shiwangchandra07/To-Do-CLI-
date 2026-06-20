/*
    Simple Command-Line To-Do App in C++
    -------------------------------------
    Features:
      1. Add a task
      2. View all tasks
      3. Mark a task as done
      4. Delete a task
      5. Save tasks to file (todo.txt) - auto on exit
      6. Load tasks from file on startup

    Concepts used (good talking points for interviews):
      - OOP: class with encapsulated data + methods
      - STL: vector for dynamic storage
      - File I/O: ifstream / ofstream for persistence
      - Simple menu-driven design with a switch-case loop
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// ---------- Task ----------
// Represents a single to-do item.
class Task {
public:
    int id;
    string description;
    bool done;

    Task(int id, string description, bool done = false)
        : id(id), description(description), done(done) {}
};

// ---------- TodoList ----------
// Manages a collection of Task objects, including file persistence.
class TodoList {
private:
    vector<Task> tasks;
    int nextId;
    const string filename = "todo.txt";

public:
    TodoList() : nextId(1) {
        loadFromFile();
    }

    // Add a new task
    void addTask(const string& description) {
        tasks.push_back(Task(nextId++, description));
        cout << "Task added successfully!\n";
    }

    // Display all tasks
    void viewTasks() const {
        if (tasks.empty()) {
            cout << "No tasks yet. Add one!\n";
            return;
        }
        cout << "\n--- Your Tasks ---\n";
        for (const auto& t : tasks) {
            cout << "[" << (t.done ? 'X' : ' ') << "] "
                 << t.id << ". " << t.description << "\n";
        }
        cout << "------------------\n";
    }

    // Mark a task as done by id
    void markDone(int id) {
        for (auto& t : tasks) {
            if (t.id == id) {
                t.done = true;
                cout << "Task " << id << " marked as done.\n";
                return;
            }
        }
        cout << "Task with id " << id << " not found.\n";
    }

    // Delete a task by id
    void deleteTask(int id) {
        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            if (it->id == id) {
                tasks.erase(it);
                cout << "Task " << id << " deleted.\n";
                return;
            }
        }
        cout << "Task with id " << id << " not found.\n";
    }

    // Save all tasks to file (format: id|done|description)
    void saveToFile() const {
        ofstream outFile(filename);
        for (const auto& t : tasks) {
            outFile << t.id << "|" << t.done << "|" << t.description << "\n";
        }
        outFile.close();
    }

    // Load tasks from file at startup
    void loadFromFile() {
        ifstream inFile(filename);
        if (!inFile) return; // no file yet, that's fine

        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;

            size_t firstSep = line.find('|');
            size_t secondSep = line.find('|', firstSep + 1);
            if (firstSep == string::npos || secondSep == string::npos) continue;

            int id = stoi(line.substr(0, firstSep));
            bool done = stoi(line.substr(firstSep + 1, secondSep - firstSep - 1));
            string desc = line.substr(secondSep + 1);

            tasks.push_back(Task(id, desc, done));
            if (id >= nextId) nextId = id + 1;
        }
        inFile.close();
    }
};

// Helper: clears bad input from cin
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMenu() {
    cout << "\n===== TO-DO APP =====\n";
    cout << "1. Add Task\n";
    cout << "2. View Tasks\n";
    cout << "3. Mark Task as Done\n";
    cout << "4. Delete Task\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    TodoList list;
    int choice;

    cout << "Welcome to your C++ To-Do App!\n";

    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            clearInput();
            continue;
        }
        clearInput(); // remove leftover newline before getline

        if (choice == 1) {
            string desc;
            cout << "Enter task description: ";
            getline(cin, desc);
            if (desc.empty()) {
                cout << "Description cannot be empty.\n";
            } else {
                list.addTask(desc);
            }
        } else if (choice == 2) {
            list.viewTasks();
        } else if (choice == 3) {
            int id;
            cout << "Enter task ID to mark as done: ";
            cin >> id;
            clearInput();
            list.markDone(id);
        } else if (choice == 4) {
            int id;
            cout << "Enter task ID to delete: ";
            cin >> id;
            clearInput();
            list.deleteTask(id);
        } else if (choice == 5) {
            list.saveToFile();
            cout << "Tasks saved. Goodbye!\n";
            break;
        } else {
            cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}