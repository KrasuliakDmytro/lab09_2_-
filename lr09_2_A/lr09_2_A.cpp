#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Speciality
{
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECONOMICS,
    PHYSICS_INFORMATICS,
    LABOR_TRAINING
};

string GetSpecialityName(Speciality s)
{
    switch (s)
    {
    case COMPUTER_SCIENCE: return "Комп'ютерні науки";
    case INFORMATICS: return "Інформатика";
    case MATH_ECONOMICS: return "Математика та економіка";
    case PHYSICS_INFORMATICS: return "Фізика та інформатика";
    case LABOR_TRAINING: return "Трудове навчання";
    }
    return "";
}

struct Student
{
    string surname;
    int course;
    Speciality speciality;
    int physics;
    int math;
    int informatics;
};

double GetAverage(Student s)
{
    return (s.physics + s.math + s.informatics) / 3.0;
}

void InputStudents(Student* s, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nСтудент №" << i + 1 << endl;

        cout << "Прізвище: ";
        cin >> s[i].surname;

        do
        {
            cout << "Курс: ";
            cin >> s[i].course;
        } while (s[i].course < 1 || s[i].course > 6);

        int spec;
        do
        {
            cout << "Спеціальність:\n";
            cout << "0 - Комп'ютерні науки\n";
            cout << "1 - Інформатика\n";
            cout << "2 - Математика та економіка\n";
            cout << "3 - Фізика та інформатика\n";
            cout << "4 - Трудове навчання\n";
            cin >> spec;
        } while (spec < 0 || spec > 4);

        s[i].speciality = (Speciality)spec;

        cout << "Оцінка з фізики: ";
        cin >> s[i].physics;

        cout << "Оцінка з математики: ";
        cin >> s[i].math;

        cout << "Оцінка з інформатики: ";
        cin >> s[i].informatics;
    }
}

void PrintStudents(Student* s, int n)
{
    cout << "\n-------------------------------------------------------------------------------------\n";
    cout << "| № | Прізвище        | Курс | Спеціальність            | Фіз | Мат | Інф | Сер.бал |\n";   
    cout << "-------------------------------------------------------------------------------------\n";
    for (int i = 0; i < n; i++)
    {
        cout << "| " << setw(1) << i + 1 << " "
            << "| " << setw(16) << left << s[i].surname
            << "| " << setw(4) << s[i].course
            << " | " << setw(24) << GetSpecialityName(s[i].speciality)
            << " | " << setw(3) << s[i].physics
            << " | " << setw(3) << s[i].math
            << " | " << setw(3) << s[i].informatics
            << " | " << setw(7) << fixed << setprecision(2) << GetAverage(s[i])
            << " |\n";
    }
    
    cout << "-------------------------------------------------------------------------------------\n";
}

// --- Функція виводу через індексний масив ---
void PrintStudentsByIndex(Student* s, int* index, int n)
{
    cout << "\n-------------------------------------------------------------------------------------\n";
    cout << "| № | Прізвище        | Курс | Спеціальність            | Фіз | Мат | Інф | Сер.бал |\n";    
    cout << "-------------------------------------------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        Student st = s[index[i]]; // беремо студента за індексом
        cout << "| " << setw(1) << i + 1 << " "
            << "| " << setw(16) << left << st.surname
            << "| " << setw(4) << st.course
            << " | " << setw(24) << GetSpecialityName(st.speciality)
            << " | " << setw(3) << st.physics
            << " | " << setw(3) << st.math
            << " | " << setw(3) << st.informatics
            << " | " << setw(7) << fixed << setprecision(2) << GetAverage(st)
            << " |\n";
    }
    cout << "-------------------------------------------------------------------------------------\n";
}

void SortStudents(Student* s, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
        {
            double avg1 = GetAverage(s[j]);
            double avg2 = GetAverage(s[j + 1]);

            if (avg1 < avg2 ||
                (avg1 == avg2 && s[j].surname < s[j + 1].surname) ||
                (avg1 == avg2 && s[j].surname == s[j + 1].surname && s[j].course > s[j + 1].course))
            {
                swap(s[j], s[j + 1]);
            }
        }
}

void BuildIndexArray(Student* s, int n, int* index)
{
    for (int i = 0; i < n; i++)
        index[i] = i;

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
        {
            Student a = s[index[j]];
            Student b = s[index[j + 1]];

            double avg1 = GetAverage(a);
            double avg2 = GetAverage(b);

            if (avg1 > avg2 ||
                (avg1 == avg2 && a.surname > b.surname) ||
                (avg1 == avg2 && a.surname == b.surname && a.course > b.course))
            {
                swap(index[j], index[j + 1]);
            }
        }
}

int BinarySearch(Student* s, int* index, int n, string surname, int course, double avg)
{
    int left = 0;
    int right = n - 1;

    while (left <= right)
    {
        int mid = (left + right) / 2;

        Student st = s[index[mid]];
        double a = GetAverage(st);

        if (abs(a - avg) < 0.01 && st.surname == surname && st.course == course)
            return index[mid];

        if (a < avg)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

void PrintMenu()
{
    cout << "\nМеню\n";
    cout << "1 - Ввести студентів\n";
    cout << "2 - Вивести таблицю\n";
    cout << "3 - Фізично впорядкувати масив\n";
    cout << "4 - Побудувати індексний масив\n";
    cout << "5 - Бінарний пошук\n";
    cout << "6 - Вивести таблицю через індексний масив\n";
    cout << "0 - Вихід\n";
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int n;
    cout << "Кількість студентів: ";
    cin >> n;

    Student* students = new Student[n];
    int* index = new int[n];

    int choice;

    do
    {
        PrintMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            InputStudents(students, n);
            break;

        case 2:
            PrintStudents(students, n);
            break;

        case 3:
            SortStudents(students, n);
            cout << "Масив відсортовано.\n";
            break;

        case 4:
            BuildIndexArray(students, n, index);
            cout << "Індексний масив побудовано.\n";
            break;

        case 5:
        {
            string surname;
            int course;
            double avg;

            cout << "Прізвище: ";
            cin >> surname;

            cout << "Курс: ";
            cin >> course;

            cout << "Середній бал: ";
            cin >> avg;

            int pos = BinarySearch(students, index, n, surname, course, avg);

            if (pos != -1)
                cout << "Студент знайдений.\n";
            else
                cout << "Студента не знайдено.\n";

            break;
        }

        case 6:
            PrintStudentsByIndex(students, index, n);
            break;
        }

    } while (choice != 0);

    delete[] students;
    delete[] index;

    return 0;
}