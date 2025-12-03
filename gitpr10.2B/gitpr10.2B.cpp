// gitpr10.2B.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

enum Specialty { CS, INF, MATH_ECON, PHYS_INF, LABOR };

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    string lastName;
    int course;
    Specialty spec;
    int physics;
    int math;
    ThirdGrade tg;
};

string SpecialtyToString(Specialty s) {
    switch (s) {
    case CS: return "Computer Science";
    case INF: return "Informatics";
    case MATH_ECON: return "Mathematics & Economy";
    case PHYS_INF: return "Physics & Informatics";
    case LABOR: return "Labor Education";
    }
    return "";
}

void EnterStudents(Student* students, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nStudent #" << i + 1 << "\nLast name: ";
        cin >> students[i].lastName;

        do {
            cout << "Course (1-6): ";
            cin >> students[i].course;
        } while (students[i].course < 1 || students[i].course > 6);

        int sp;
        do {
            cout << "Specialty (0-CS,1-INF,2-MATH_ECON,3-PHYS_INF,4-LABOR): ";
            cin >> sp;
        } while (sp < 0 || sp > 4);
        students[i].spec = (Specialty)sp;

        do {
            cout << "Physics grade (0-5): ";
            cin >> students[i].physics;
        } while (students[i].physics < 0 || students[i].physics > 5);

        do {
            cout << "Math grade (0-5): ";
            cin >> students[i].math;
        } while (students[i].math < 0 || students[i].math > 5);

        if (students[i].spec == CS) {
            do {
                cout << "Programming grade (0-5): ";
                cin >> students[i].tg.programming;
            } while (students[i].tg.programming < 0 || students[i].tg.programming > 5);
        }
        else if (students[i].spec == INF) {
            do {
                cout << "Numerical Methods grade (0-5): ";
                cin >> students[i].tg.numericalMethods;
            } while (students[i].tg.numericalMethods < 0 || students[i].tg.numericalMethods > 5);
        }
        else {
            do {
                cout << "Pedagogy grade (0-5): ";
                cin >> students[i].tg.pedagogy;
            } while (students[i].tg.pedagogy < 0 || students[i].tg.pedagogy > 5);
        }
    }
}

void DisplayTable(Student* students, int n) {
    const int wNo = 5, wLast = 15, wCourse = 8, wSpec = 22,
        wPhys = 8, wMath = 8, wProg = 12, wNum = 12, wPed = 12;

    int width = wNo + wLast + wCourse + wSpec + wPhys + wMath + wProg + wNum + wPed + 20;

    cout << string(width, '-') << "\n"
        << setw((width - 20) / 2) << "" << "Student Records"
        << setw((width - 20) / 2) << "" << "\n"
        << string(width, '-') << "\n";

    cout << "| " << setw(wNo) << left << "No"
        << "| " << setw(wLast) << left << "Last Name"
        << "| " << setw(wCourse) << left << "Course"
        << "| " << setw(wSpec) << left << "Specialty"
        << "| " << setw(wPhys) << left << "Physics"
        << "| " << setw(wMath) << left << "Math"
        << "| " << setw(wProg) << left << "Programming"
        << "| " << setw(wNum) << left << "NumMethods"
        << "| " << setw(wPed) << left << "Pedagogy"
        << " |\n";

    cout << string(width, '-') << "\n";

    for (int i = 0; i < n; i++) {
        cout << "| " << setw(wNo) << left << i + 1
            << "| " << setw(wLast) << left << students[i].lastName
            << "| " << setw(wCourse) << left << students[i].course
            << "| " << setw(wSpec) << left << SpecialtyToString(students[i].spec)
            << "| " << setw(wPhys) << left << students[i].physics
            << "| " << setw(wMath) << left << students[i].math;

        cout << "| " << setw(wProg) << left << (students[i].spec == CS ? to_string(students[i].tg.programming) : "-")
            << "| " << setw(wNum) << left << (students[i].spec == INF ? to_string(students[i].tg.numericalMethods) : "-")
            << "| " << setw(wPed) << left << (students[i].spec != CS && students[i].spec != INF ? to_string(students[i].tg.pedagogy) : "-")
            << " |\n";
    }

    cout << string(width, '-') << "\n";
}

void SortStudents(Student* students, int n) {
    sort(students, students + n, [](const Student& a, const Student& b) {
        if (a.spec != b.spec) return a.spec < b.spec;
        if (a.course != b.course) return a.course < b.course;
        return a.lastName < b.lastName;
        });
}

void CreateIndexArray(Student* students, int* idx, int n) {
    for (int i = 0;i < n;i++) idx[i] = i;

    sort(idx, idx + n, [students](int a, int b) {
        if (students[a].spec != students[b].spec) return students[a].spec < students[b].spec;
        if (students[a].course != students[b].course) return students[a].course < students[b].course;
        return students[a].lastName < students[b].lastName;
        });
}

int BinarySearch(Student* students, int n, string lname, Specialty spec, int course) {
    int l = 0, r = n - 1;

    while (l <= r) {
        int mid = (l + r) / 2;
        if (students[mid].spec < spec ||
            (students[mid].spec == spec && students[mid].course < course) ||
            (students[mid].spec == spec && students[mid].course == course && students[mid].lastName < lname))
            l = mid + 1;
        else if (students[mid].spec > spec ||
            (students[mid].spec == spec && students[mid].course > course) ||
            (students[mid].spec == spec && students[mid].course == course && students[mid].lastName > lname))
            r = mid - 1;
        else return mid;
    }

    return -1;
}

int main() {
    int n;
    cout << "Number of students: ";
    cin >> n;
    if (n <= 0) return 0;

    Student* students = new Student[n];
    EnterStudents(students, n);

    int* idxArr = new int[n];
    int choice;

    do {
        cout << "\n--- Menu ---\n";
        cout << "1. Display table\n";
        cout << "2. Physical sort\n";
        cout << "3. Index array\n";
        cout << "4. Binary search\n";
        cout << "0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1: DisplayTable(students, n); break;
        case 2: SortStudents(students, n); cout << "Students sorted.\n"; break;
        case 3: CreateIndexArray(students, idxArr, n); DisplayTable(students, n); break;
        case 4: {
            SortStudents(students, n);
            string lname; int sp, course;
            cout << "Last name: "; cin >> lname;
            cout << "Specialty (0-CS,1-INF,2-MATH_ECON,3-PHYS_INF,4-LABOR): "; cin >> sp;
            cout << "Course: "; cin >> course;
            int idx = BinarySearch(students, n, lname, (Specialty)sp, course);
            if (idx != -1) cout << "Student found: " << students[idx].lastName << "\n";
            else cout << "Student not found.\n";
        } break;
        }
    } while (choice != 0);

    delete[] students;
    delete[] idxArr;
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
