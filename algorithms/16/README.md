# Лабораторная работа №16  
## Проектирование иерархии классов. Наследование и полиморфизм

**Дисциплина:** Алгоритмы и структуры данных  
**Вариант:** 11  
**Выполнила:** Тарасенко Галина Васильевна, группа ПИЖ-б-о-25-1(2), направление 09.03.04 «Программная инженерия»  
**Проверила:** Ассистент кафедры Белик Ангелина Игоревна  

---

## Цель работы
1. Изучить механизмы наследования и полиморфизма в языке C++.
2. Освоить проектирование иерархии классов с использованием абстрактных базовых классов и чисто виртуальных методов.
3. Научиться строить диаграммы классов UML для визуализации структуры программы.
4. Реализовать систему управления задачами (Task Management System), демонстрирующую принципы объектно-ориентированного программирования и сериализации полиморфных объектов.

## Задание (Вариант 11)
1. Создать абстрактный базовый класс `Task`, содержащий общие поля (название, исполнитель, дедлайн) и чисто виртуальные методы `print()` и `serialize()`.
2. Реализовать производные классы:
   - `BugTask` (задача-баг с приоритетом).
   - `FeatureTask` (задача-фича с оценкой времени в часах).
3. Разработать класс-менеджер `TaskManager` для хранения списка задач (`std::vector<Task*>`), вывода их на экран, а также сохранения в файл и загрузки из файла.
4. Обеспечить корректное управление памятью (виртуальный деструктор, очистка вектора).
5. Построить UML-диаграмму классов.

## Ссылка на репозиторий GitHub
[https://github.com/galyatvasilevna/studies](https://github.com/galyatvasilevna/studies)

---

## Теоретическая часть
*   **Наследование** — механизм создания новых классов (производных) на основе существующих (базовых), позволяющий переиспользовать код. В C++ бывает `public`, `protected` и `private`.
*   **Полиморфизм** — способность объектов с одинаковым интерфейсом иметь различную реализацию. В C++ реализуется через виртуальные функции (динамический полиморфизм, позднее связывание).
*   **Абстрактный класс** — класс, содержащий хотя бы один чисто виртуальный метод (например, `virtual void print() = 0;`). Экземпляры такого класса создавать нельзя.
*   **UML (Unified Modeling Language)** — язык графического описания для объектного моделирования. Диаграмма классов показывает классы, их атрибуты, методы и связи (наследование, композиция, агрегация).

---

## Диаграмма классов UML

```mermaid
classDiagram
    %% Базовый абстрактный класс
    class Task {
        <<abstract>>
        #string title
        #string assignee
        #string deadline
        +print() void
        +serialize() string
        +getTitle() string
        +~Task() virtual
    }

    %% Производные классы
    class BugTask {
        -int priority
        +print() void
        +serialize() string
    }

    class FeatureTask {
        -double hours
        +print() void
        +serialize() string
    }

    %% Класс-менеджер
    class TaskManager {
        -vector~Task*~ tasks
        +addTask(Task* t) void
        +showAll() void
        +saveToFile(string filename) void
        +loadFromFile(string filename) void
        +~TaskManager()
    }

    %% Отношения
    Task <|-- BugTask : Наследование (is-a)
    Task <|-- FeatureTask : Наследование (is-a)
    TaskManager *-- Task : Композиция (содержит 0..*)
```

---

## Листинг программы с комментариями

```cpp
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
```

---

## Результаты работы

**Пример работы программы (текстовый вывод):**

```
--- TASK MANAGEMENT SYSTEM ---
1. Add Bug Task
2. Add Feature Task
3. Show All Tasks
4. Save to File
5. Load from File
0. Exit
Choose: 1
Title: FixLogin
Assignee: Ivanov
Deadline: 2025-06-01
Priority (1-3): 2

--- TASK MANAGEMENT SYSTEM ---
...
Choose: 2
Title: AddProfile
Assignee: Petrova
Deadline: 2025-06-15
Est. Hours: 8.5

--- TASK MANAGEMENT SYSTEM ---
...
Choose: 3

--- All Tasks (2) ---
[BUG] FixLogin | Assignee: Ivanov | Deadline: 2025-06-01 | Priority: 2
[FEATURE] AddProfile | Assignee: Petrova | Deadline: 2025-06-15 | Est. Hours: 8.5

--- TASK MANAGEMENT SYSTEM ---
...
Choose: 4
Saved to tasks.txt

--- TASK MANAGEMENT SYSTEM ---
...
Choose: 0
Goodbye!
```

---

## Ответы на контрольные вопросы

**1. Что такое наследование? Какие виды наследования есть в C++?**  
Наследование — это механизм ООП, позволяющий создавать новый класс на основе существующего, перенимая его свойства и методы. В C++ есть три вида наследования: `public` (открытое), `protected` (защищенное) и `private` (закрытое). Также возможно множественное наследование.

**2. Что такое открытое (public) наследование? Какое отношение оно реализует?**  
При `public` наследовании публичные члены базового класса становятся публичными в производном, а защищенные — защищенными. Оно реализует отношение «является» (is-a). В данной работе `BugTask` и `FeatureTask` являются задачами (`Task`).

**3. Что такое виртуальный метод? Для чего он нужен?**  
Виртуальный метод — это метод базового класса, объявленный с ключевым словом `virtual`. Он нужен для реализации динамического полиморфизма: при вызове через указатель или ссылку на базовый класс будет вызвана реализация метода из фактического типа объекта (производного класса), что определяется во время выполнения (позднее связывание).

**4. Что такое чисто виртуальный метод и абстрактный класс?**  
Чисто виртуальный метод — это виртуальный метод, не имеющий реализации в базовом классе (объявляется как `= 0`). Абстрактный класс — это класс, содержащий хотя бы один чисто виртуальный метод. Экземпляры абстрактного класса создавать нельзя; он предназначен только для наследования. `Task` в работе является абстрактным классом.

**5. Почему деструктор базового класса должен быть виртуальным?**  
Если удалять объект производного класса через указатель на базовый класс (например, в векторе `vector<Task*>`), то без виртуального деструктора вызовется только деструктор базового класса. Это приведет к утечке памяти (деструктор производного не сработает). Виртуальный деструктор гарантирует корректный вызов деструкторов всей цепочки наследования.

**6. Что такое позднее связывание (динамический полиморфизм)?**  
Это механизм, при котором выбор конкретной реализации виртуального метода происходит во время выполнения программы (через таблицу виртуальных функций — vtable), а не во время компиляции. Это позволяет обрабатывать объекты разных производных классов единообразно через указатель на базовый класс.

**7. Как переопределить метод в производном классе? Что такое override?**  
Метод переопределяется в производном классе путем объявления метода с той же сигнатурой, что и виртуальный метод в базовом. Ключевое слово `override` (C++11) ставится после сигнатуры и заставляет компилятор проверить, действительно ли этот метод переопределяет виртуальный метод базового класса (защита от опечаток).

**8. Что такое RTTI? Как работает dynamic_cast?**  
RTTI (Run-Time Type Information) — механизм получения информации о типе объекта во время выполнения. `dynamic_cast` — оператор приведения типа, который использует RTTI для безопасного преобразования указателей/ссылок в иерархии полиморфных классов. Если приведение невозможно, он возвращает `nullptr` (для указателей) или генерирует исключение `bad_cast` (для ссылок).

**9. Как вызвать метод базового класса из производного?**  
Используя оператор разрешения области видимости: `Task::print();`. Это позволяет обойти полиморфизм и вызвать именно реализацию базового класса.

**10. Что такое диаграмма классов UML? Какие основные элементы?**  
UML-диаграмма классов — это графическое представление структуры системы: классов, их атрибутов, методов и связей между ними. Основные элементы: класс (прямоугольник с тремя секциями), отношения наследования (стрелка с полым треугольником), композиция (ромб), агрегация (пустой ромб), ассоциация (линия).

**11. Что такое паттерн «Стратегия»? Где он применяется?**  
«Стратегия» — поведенческий паттерн проектирования, который определяет семейство алгоритмов, инкапсулирует каждый из них и делает их взаимозаменяемыми. Он позволяет выбирать алгоритм во время выполнения. Применяется, например, для реализации различных способов сортировки или разных форматов сохранения файлов. (В данной работе не реализован, но является классическим примером применения полиморфизма).

**12. Что такое виртуальный деструктор? Почему он важен?**  
См. вопрос 5. Виртуальный деструктор объявляется как `virtual ~Task()`. Он критически важен для предотвращения утечек памяти при работе с полиморфными контейнерами (как в `TaskManager`).

---

## Выводы
В ходе выполнения лабораторной работы была спроектирована и реализована иерархия классов на C++. Изучены механизмы наследования (созданы классы `BugTask` и `FeatureTask` на основе абстрактного `Task`) и динамического полиморфизма (использование виртуальных методов `print()` и `serialize()`). Особое внимание уделено правильному управлению памятью: использованию виртуального деструктора и очистке динамически выделенных объектов в `TaskManager`. Получены навыки построения UML-диаграмм классов и сериализации полиморфных объектов в файл.

---

**Ссылка на репозиторий:**  
[https://github.com/galyatvasilevna/studies](https://github.com/galyatvasilevna/studies)