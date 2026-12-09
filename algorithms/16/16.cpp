#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// БАЗОВЫЙ АБСТРАКТНЫЙ КЛАСС: Задача (Task)
class Task {
protected:
    string title;
    string assignee;
    string deadline;

public:
    Task(string t, string a, string d) : title(t), assignee(a), deadline(d) {}
    virtual ~Task() {} // Виртуальный деструктор ОБЯЗАТЕЛЕН

    // Чисто виртуальные методы (делают класс абстрактным)
    virtual void print() const = 0;
    virtual string serialize() const = 0;

    string getTitle() const { return title; }
};

// ПРОИЗВОДНЫЕ КЛАССЫ (Наследники)

// 1. Задача типа "Баг" (с приоритетом)
class BugTask : public Task {
    int priority; // 1 - низкий, 2 - средний, 3 - высокий
public:
    BugTask(string t, string a, string d, int p) : Task(t, a, d), priority(p) {}

    void print() const override {
        cout << "[BUG] " << title << " | Assignee: " << assignee 
             << " | Deadline: " << deadline << " | Priority: " << priority << "\n";
    }

    string serialize() const override {
        return "BUG;" + title + ";" + assignee + ";" + deadline + ";" + to_string(priority);
    }
};

// 2. Задача типа "Фича" (с оценкой времени)
class FeatureTask : public Task {
    double hours;
public:
    FeatureTask(string t, string a, string d, double h) : Task(t, a, d), hours(h) {}

    void print() const override {
        cout << "[FEATURE] " << title << " | Assignee: " << assignee 
             << " | Deadline: " << deadline << " | Est. Hours: " << hours << "\n";
    }

    string serialize() const override {
        return "FEATURE;" + title + ";" + assignee + ";" + deadline + ";" + to_string(hours);
    }
};

// МЕНЕДЖЕР ЗАДАЧ (Хранит список, сохраняет/загружает)
class TaskManager {
    vector<Task*> tasks;

public:
    ~TaskManager() {
        for (Task* t : tasks) delete t; // Очистка памяти
    }

    void addTask(Task* t) {
        tasks.push_back(t);
    }

    void showAll() const {
        cout << "\n--- All Tasks (" << tasks.size() << ") ---\n";
        for (const Task* t : tasks) t->print();
    }

    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) return;
        for (const Task* t : tasks) {
            file << t->serialize() << "\n";
        }
        file.close();
        cout << "Saved to " << filename << "\n";
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "File not found!\n";
            return;
        }
        
        // Очищаем текущие задачи перед загрузкой
        for (Task* t : tasks) delete t;
        tasks.clear();

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string type, title, assignee, deadline, extra;
            
            getline(ss, type, ';');
            getline(ss, title, ';');
            getline(ss, assignee, ';');
            getline(ss, deadline, ';');
            getline(ss, extra, ';');

            if (type == "BUG") {
                tasks.push_back(new BugTask(title, assignee, deadline, stoi(extra)));
            } else if (type == "FEATURE") {
                tasks.push_back(new FeatureTask(title, assignee, deadline, stod(extra)));
            }
        }
        file.close();
        cout << "Loaded from " << filename << "\n";
    }
};

int main() {
    TaskManager manager;
    int choice;

    do {
        cout << "\n--- TASK MANAGEMENT SYSTEM ---\n";
        cout << "1. Add Bug Task\n";
        cout << "2. Add Feature Task\n";
        cout << "3. Show All Tasks\n";
        cout << "4. Save to File\n";
        cout << "5. Load from File\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {
            string t, a, d; int p;
            cout << "Title: "; cin >> t;
            cout << "Assignee: "; cin >> a;
            cout << "Deadline: "; cin >> d;
            cout << "Priority (1-3): "; cin >> p;
            manager.addTask(new BugTask(t, a, d, p));
        } 
        else if (choice == 2) {
            string t, a, d; double h;
            cout << "Title: "; cin >> t;
            cout << "Assignee: "; cin >> a;
            cout << "Deadline: "; cin >> d;
            cout << "Est. Hours: "; cin >> h;
            manager.addTask(new FeatureTask(t, a, d, h));
        }
        else if (choice == 3) {
            manager.showAll();
        }
        else if (choice == 4) {
            manager.saveToFile("tasks.txt");
        }
        else if (choice == 5) {
            manager.loadFromFile("tasks.txt");
        }
    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}
