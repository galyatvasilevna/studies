# Лабораторная работа №17  
## Реализация мини-проекта с использованием алгоритмов и структур данных

**Дисциплина:** Алгоритмы и структуры данных  
**Вариант:** 11  
**Выполнила:** Тарасенко Галина Васильевна, группа ПИЖ-б-о-25-1(2), направление 09.03.04 «Программная инженерия»  
**Проверила:** Ассистент кафедры Белик Ангелина Игоревна  

---

## Цель работы
1. Систематизировать и закрепить знания по объектно-ориентированному программированию (наследование, полиморфизм).
2. Изучить и применить на практике стандартные алгоритмы STL (сортировка `std::sort`, поиск).
3. Освоить обработку исключительных ситуаций (exceptions) для повышения надежности программы.
4. Реализовать мини-проект «Система управления видами спорта» с возможностью сохранения и загрузки данных из файла.

## Задание (Вариант 11)
1. Создать абстрактный базовый класс `Sport` с общими полями (название, количество игроков, популярность) и чисто виртуальными методами.
2. Реализовать производные классы: `Football` (футбол), `Basketball` (баскетбол), `Tennis` (теннис).
3. Разработать класс `SportManager` для управления коллекцией объектов:
   - Хранение в `std::vector<Sport*>`.
   - Добавление, вывод на экран.
   - Сортировка по количеству игроков и по популярности (с использованием лямбда-выражений).
   - Поиск по названию и по типу спорта.
   - Сохранение и загрузка из файла (сериализация/десериализация).
4. Реализовать обработку исключений (неверный ввод, пустая коллекция, ошибки файловых операций).

## Ссылка на репозиторий GitHub
[https://github.com/galyatvasilevna/studies](https://github.com/galyatvasilevna/studies)

---

## Теоретическая часть
*   **STL (Standard Template Library)** — стандартная библиотека шаблонов C++. В данной работе активно используется контейнер `std::vector` и алгоритм `std::sort`.
*   **Алгоритм `std::sort`** — эффективный алгоритм сортировки (обычно Introsort), принимающий итераторы начала/конца и компаратор. В работе используются лямбда-функции в качестве компараторов.
*   **Обработка исключений** — механизм `try-catch-throw`, позволяющий отделить логику обработки ошибок от основного кода. Используются стандартные исключения: `invalid_argument`, `logic_error`, `runtime_error`, `out_of_range`.
*   **Сериализация** — процесс преобразования объекта в последовательность байтов (в данном случае — в строку) для сохранения в файл. **Десериализация** — обратный процесс восстановления объекта из строки.

---

## Диаграмма классов UML

```mermaid
classDiagram
    class Sport {
        <<abstract>>
        #string name
        #int players
        #int popularity
        +Sport(name, players, popularity)
        +getName() string
        +getPlayers() int
        +getPopularity() int
        +getType()* string
        +print()* void
        +serialize()* string
        +~Sport() virtual
    }

    class Football {
        +Football(name, players, popularity)
        +getType() string
        +print() void
        +serialize() string
    }

    class Basketball {
        +Basketball(name, players, popularity)
        +getType() string
        +print() void
        +serialize() string
    }

    class Tennis {
        +Tennis(name, players, popularity)
        +getType() string
        +print() void
        +serialize() string
    }

    class SportManager {
        -vector~Sport*~ sports
        +addSport(Sport* s) void
        +showAll() void
        +sortByPlayers() void
        +sortByPopularity() void
        +findByName(string n) void
        +findByType(string t) void
        +saveToFile(string filename) void
        +loadFromFile(string filename) void
        +~SportManager()
    }

    Sport <|-- Football : Наследование
    Sport <|-- Basketball : Наследование
    Sport <|-- Tennis : Наследование
    SportManager *-- Sport : Композиция
```

---

## Листинг программы с комментариями

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <memory>

using namespace std;

// ============================================================
// 1. ИЕРАРХИЯ КЛАССОВ
// ============================================================

// Базовый абстрактный класс
class Sport {
protected:
    string name;
    int players;
    int popularity;

public:
    Sport(string n, int p, int pop) : name(n), players(p), popularity(pop) {}
    virtual ~Sport() {} // Виртуальный деструктор обязателен

    string getName() const { return name; }
    int getPlayers() const { return players; }
    int getPopularity() const { return popularity; }

    // Чисто виртуальные методы (делают класс абстрактным)
    virtual string getType() const = 0;
    virtual void print() const = 0;
    virtual string serialize() const = 0;
};

// Производный класс 1: Футбол
class Football : public Sport {
public:
    Football(string n, int p, int pop) : Sport(n, p, pop) {}
    
    string getType() const override { return "Football"; }
    
    void print() const override {
        cout << "[Football] " << name << " | Players: " << players 
             << " | Popularity: " << popularity << "/100\n";
    }
    string serialize() const override {
        return "Football;" + name + ";" + to_string(players) + ";" + to_string(popularity);
    }
};

// Производный класс 2: Баскетбол
class Basketball : public Sport {
public:
    Basketball(string n, int p, int pop) : Sport(n, p, pop) {}
    
    string getType() const override { return "Basketball"; }
    
    void print() const override {
        cout << "[Basketball] " << name << " | Players: " << players 
             << " | Popularity: " << popularity << "/100\n";
    }
    string serialize() const override {
        return "Basketball;" + name + ";" + to_string(players) + ";" + to_string(popularity);
    }
};

// Производный класс 3: Теннис
class Tennis : public Sport {
public:
    Tennis(string n, int p, int pop) : Sport(n, p, pop) {}
    
    string getType() const override { return "Tennis"; }
    
    void print() const override {
        cout << "[Tennis] " << name << " | Players: " << players 
             << " | Popularity: " << popularity << "/100\n";
    }
    string serialize() const override {
        return "Tennis;" + name + ";" + to_string(players) + ";" + to_string(popularity);
    }
};

// ============================================================
// 2. КЛАСС-МЕНЕДЖЕР (STL, Сортировка, Поиск, Сериализация)
// ============================================================
class SportManager {
    vector<Sport*> sports; // STL-контейнер

public:
    ~SportManager() {
        for (Sport* s : sports) delete s; // Очистка памяти
    }

    void addSport(Sport* s) {
        sports.push_back(s);
    }

    void showAll() const {
        if (sports.empty()) throw logic_error("Collection is empty!");
        cout << "\n--- All Sports ---\n";
        for (const Sport* s : sports) s->print();
    }

    // Сортировка по количеству игроков
    void sortByPlayers() {
        if (sports.empty()) throw logic_error("Collection is empty!");
        sort(sports.begin(), sports.end(), [](Sport* a, Sport* b) {
            return a->getPlayers() < b->getPlayers();
        });
        cout << "Sorted by players count.\n";
    }

    // Сортировка по популярности
    void sortByPopularity() {
        if (sports.empty()) throw logic_error("Collection is empty!");
        sort(sports.begin(), sports.end(), [](Sport* a, Sport* b) {
            return a->getPopularity() > b->getPopularity();
        });
        cout << "Sorted by popularity.\n";
    }

    // Поиск по названию
    void findByName(const string& searchName) {
        if (sports.empty()) throw logic_error("Collection is empty!");
        bool found = false;
        for (const Sport* s : sports) {
            if (s->getName() == searchName) {
                s->print();
                found = true;
            }
        }
        if (!found) cout << "Sport with name '" << searchName << "' not found.\n";
    }

    // Поиск по виду (типу)
    void findByType(const string& searchType) {
        if (sports.empty()) throw logic_error("Collection is empty!");
        bool found = false;
        for (const Sport* s : sports) {
            if (s->getType() == searchType) {
                s->print();
                found = true;
            }
        }
        if (!found) cout << "Sports of type '" << searchType << "' not found.\n";
    }

    // Сериализация: Сохранение в файл
    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) throw runtime_error("Cannot open file for writing: " + filename);
        
        for (const Sport* s : sports) {
            file << s->serialize() << "\n";
        }
        cout << "Data saved to " << filename << "\n";
    }

    // Десериализация: Загрузка из файла
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) throw runtime_error("Cannot open file for reading: " + filename);

        // Очищаем текущий список
        for (Sport* s : sports) delete s;
        sports.clear();

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string type, name, playersStr, popStr;
            
            getline(ss, type, ';');
            getline(ss, name, ';');
            getline(ss, playersStr, ';');
            getline(ss, popStr, ';');

            int p = stoi(playersStr);
            int pop = stoi(popStr);

            if (type == "Football") sports.push_back(new Football(name, p, pop));
            else if (type == "Basketball") sports.push_back(new Basketball(name, p, pop));
            else if (type == "Tennis") sports.push_back(new Tennis(name, p, pop));
        }
        cout << "Data loaded from " << filename << "\n";
    }
};

// ============================================================
// 3. ГЛАВНАЯ ФУНКЦИЯ (Меню и Обработка исключений)
// ============================================================
int main() {
    SportManager manager;
    int choice = -1;

    while (choice != 0) {
        cout << "\n--- SPORT MANAGEMENT SYSTEM ---\n";
        cout << "1. Add Sport (Football/Basketball/Tennis)\n";
        cout << "2. Show All\n";
        cout << "3. Sort by Players\n";
        cout << "4. Sort by Popularity\n";
        cout << "5. Find by Name\n";
        cout << "6. Find by Type\n";
        cout << "7. Save to File\n";
        cout << "8. Load from File\n";
        cout << "0. Exit\n";
        cout << "Choose: ";

        try {
            cin >> choice;
            // ЗАЩИТА ОТ БУКВ: Если ввели не число, cin.fail() вернет true
            if (cin.fail()) {
                cin.clear(); // Сбрасываем флаг ошибки
                cin.ignore(10000, '\n'); // Очищаем буфер от мусора
                throw invalid_argument("Please enter a valid number from 0 to 8.");
            }

            if (choice == 1) {
                string type, name;
                int players, pop;
                cout << "Type (Football/Basketball/Tennis): "; cin >> type;
                cout << "Name (e.g. World Cup): "; cin >> name;
                cout << "Players count: "; cin >> players;
                cout << "Popularity (0-100): "; cin >> pop;

                if (type == "Football") manager.addSport(new Football(name, players, pop));
                else if (type == "Basketball") manager.addSport(new Basketball(name, players, pop));
                else if (type == "Tennis") manager.addSport(new Tennis(name, players, pop));
                else throw invalid_argument("Unknown sport type!");
            }
            else if (choice == 2) manager.showAll();
            else if (choice == 3) manager.sortByPlayers();
            else if (choice == 4) manager.sortByPopularity();
            else if (choice == 5) {
                string n; cout << "Enter name: "; cin >> n;
                manager.findByName(n);
            }
            else if (choice == 6) {
                string t; cout << "Enter type (Football/Basketball/Tennis): "; cin >> t;
                manager.findByType(t);
            }
            else if (choice == 7) manager.saveToFile("sports.txt");
            else if (choice == 8) manager.loadFromFile("sports.txt");
            else if (choice != 0) cout << "Invalid menu option.\n";

        }
        catch (const invalid_argument& e) {
            cout << "\n[Input Error] " << e.what() << "\n";
        }
        catch (const logic_error& e) {
            cout << "\n[Logic Error] " << e.what() << "\n";
        }
        catch (const runtime_error& e) {
            cout << "\n[File Error] " << e.what() << "\n";
        }
        catch (const out_of_range& e) {
            cout << "\n[Range Error] " << e.what() << "\n";
        }
        catch (...) {
            cout << "\n[Unknown Error] Something went wrong.\n";
        }
    }
    cout << "Goodbye!\n";
    return 0;
}
```

---

## Результаты работы

```text
--- SPORT MANAGEMENT SYSTEM ---
1. Add Sport (Football/Basketball/Tennis)
2. Show All
3. Sort by Players
4. Sort by Popularity
5. Find by Name
6. Find by Type
7. Save to File
8. Load from File
0. Exit
Choose: 1
Type (Football/Basketball/Tennis): Football
Name (e.g. World Cup): a
Players count: 11
Popularity (0-100): 3

--- SPORT MANAGEMENT SYSTEM ---
...
Choose: 2

--- All Sports ---
[Football] a | Players: 11 | Popularity: 3/100

--- SPORT MANAGEMENT SYSTEM ---
...
Choose: 0
Goodbye!
```

---

## Выводы
В ходе выполнения лабораторной работы был успешно реализован мини-проект «Система управления видами спорта». Закреплены навыки работы с наследованием и полиморфизмом (иерархия `Sport` -> `Football`/`Basketball`/`Tennis`). Освоено применение алгоритмов STL: контейнер `std::vector`, алгоритм `std::sort` с лямбда-компараторами для гибкой сортировки по различным критериям. Реализован механизм сериализации и десериализации объектов для сохранения состояния программы между запусками. Особое внимание уделено отказоустойчивости: внедрена система обработки исключений (`try-catch`), защищающая программу от аварийного завершения при неверном пользовательском вводе или ошибках доступа к файлам.

---

**Ссылка на репозиторий:**  
[https://github.com/galyatvasilevna/studies](https://github.com/galyatvasilevna/studies)