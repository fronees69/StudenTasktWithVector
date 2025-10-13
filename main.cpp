#include <iostream>
#include <string>
#include <fstream>
#include <Windows.h>
#include <cctype>
#include <vector>
#include <algorithm>

using namespace std;

struct Student
{
    string name;
    string surname;
    string group;
    int age;
};

bool isValidName(const string& str)
{
    if (str.empty()) return false;
    for (char ch : str)
    {
        if (!isalpha(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

void sortByAlph(vector<Student> students) {
    if (students.empty()) {
        cout << "Spisok studentov pust. Nechego sortirovat.\n";
        return;
    }
    sort(students.begin(), students.end(), [](const Student& a, const Student& b)
        {
            return a.surname < b.surname;
        });
    cout << "Spisok otsortirovan po familii.\n";
    showStudents(students);
}

void saveToFile(const vector<Student>& students)
{
    const string FILE_OF_DATA = "Database.txt";
    ofstream fout(FILE_OF_DATA);
    if (!fout)
    {
        cout << "Ошибка открытия файла\n";
        return;
    }
    fout << students.size() << endl;
    for (const auto& s : students)
    {
        fout << s.name << " " << s.surname << " " << s.age << " " << s.group << endl;
    }
    fout.close();
}

void loadFile(vector<Student>& students)
{
    const string FILE_OF_DATA = "Database.txt";
    ifstream fin(FILE_OF_DATA);
    if (!fin)
    {
        cout << "Файл не найден\n";
        return;
    }
    int count;
    fin >> count;
    students.resize(count);
    for (int i = 0; i < count; i++)
    {
        fin >> students[i].name >> students[i].surname >> students[i].age >> students[i].group;
    }
    fin.close();
    sortStudent(students);
}

void showMenu()
{
    cout << "\n ========= Меню =========\n";
    cout << "1. Показать всех студентов\n";
    cout << "2. Добавить студента\n";
    cout << "3. Изменить студента\n";
    cout << "4. Удалить студента\n";
    cout << "5. Найти студента\n";
    cout << "0. Выход\n";
    cout << "Выберите пункт: ";
}

void showStudents(const vector<Student>& students)
{
    if (students.empty())
    {
        cout << "Список студентов пуст.\n";
        return;
    }
    for (size_t i = 0; i < students.size(); i++)
    {
        cout << i + 1 << ". " << students[i].name << " "
            << students[i].surname << ", возраст: "
            << students[i].age << ", Класс: "
            << students[i].group << endl;
    }
}

void addStudent(vector<Student>& students)
{
    Student s;
    cout << "Введите имя: ";
    cin >> s.name;
    while (!isValidName(s.name))
    {
        cout << "Имя должно содержать только буквы. Повторите ввод: ";
        cin >> s.name;
    }

    cout << "Введите фамилию: ";
    cin >> s.surname;
    while (!isValidName(s.surname))
    {
        cout << "Фамилия должна содержать только буквы. Повторите ввод: ";
        cin >> s.surname;
    }

    cout << "Введите возраст: ";
    while (!(cin >> s.age) || s.age < 10 || s.age > 100)
    {
        cout << "Возраст должен быть числом от 10 до 100. Повторите ввод: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Введите класс студента: ";
    cin >> s.group;
    while (s.group.empty())
    {
        cout << "Класс не может быть пустым. Повторите ввод: ";
        cin >> s.group;
    }

    students.push_back(s);
    sortStudent(students);
    cout << "Студент добавлен.\n";
    saveToFile(students);
}

void changeStudent(vector<Student>& students)
{
    if (students.empty())
    {
        cout << "Нет студентов для изменения.\n";
        return;
    }

    showStudents(students);
    cout << "Введите номер студента для изменения: ";
    int index;
    while (!(cin >> index) || index <= 0 || index > students.size())
    {
        cout << "Неправильный номер. Повторите ввод: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    index--;

    cout << "Введите новое имя: ";
    cin >> students[index].name;
    while (!isValidName(students[index].name))
    {
        cout << "Имя должно содержать только буквы. Повторите ввод: ";
        cin >> students[index].name;
    }

    cout << "Введите новую фамилию: ";
    cin >> students[index].surname;
    while (!isValidName(students[index].surname))
    {
        cout << "Фамилия должна содержать только буквы. Повторите ввод: ";
        cin >> students[index].surname;
    }

    cout << "Введите новый возраст: ";
    while (!(cin >> students[index].age) || students[index].age < 10 || students[index].age > 100)
    {
        cout << "Возраст должен быть числом от 10 до 100. Повторите ввод: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Введите новый класс студента: ";
    cin >> students[index].group;
    while (students[index].group.empty())
    {
        cout << "Класс не может быть пустым. Повторите ввод: ";
        cin >> students[index].group;
    }

    sortStudent(students);
    cout << "Данные студента обновлены.\n";
    saveToFile(students);
}

void deleteStudent(vector<Student>& students)
{
    if (students.empty())
    {
        cout << "Нет студентов для удаления.\n";
        return;
    }

    showStudents(students);
    cout << "Введите номер студента для удаления: ";
    int index;
    while (!(cin >> index) || index <= 0 || index > students.size())
    {
        cout << "Неправильный номер. Повторите ввод: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    index--;

    students.erase(students.begin() + index);
    sortStudent(students);
    cout << "Студент удалён.\n";
    saveToFile(students);
}

void searchStudent(const vector<Student>& students)
{
    if (students.empty())
    {
        cout << "Список пуст.\n";
        return;
    }

    string studentSurname;
    cout << "Введите фамилию для поиска: ";
    cin >> studentSurname;

    bool isFound = false;
    for (size_t i = 0; i < students.size(); i++)
    {
        if (students[i].surname == studentSurname)
        {
            cout << i + 1 << ". " << students[i].name << " " << students[i].surname
                << ", группа: " << students[i].group << ", возраст: " << students[i].age << endl;
            isFound = true;
        }
    }
    if (!isFound)
    {
        cout << "Студент не найден.\n";
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Student> students;
    loadFile(students);

    while (true)
    {
        showMenu();
        int choice;
        if (!(cin >> choice))
        {
            cout << "Ошибка ввода. Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            showStudents(students);
            break;
        case 2:
            addStudent(students);
            break;
        case 3:
            changeStudent(students);
            break;
        case 4:
            deleteStudent(students);
            break;
        case 5:
            searchStudent(students);
            break;
        case 0:
            cout << "Выход.\n";
            return 0;
        default:
            cout << "Неверный выбор, попробуйте ещё раз.\n";
        }
    }
}



