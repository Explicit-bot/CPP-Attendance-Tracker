#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

class Subject {
private:
    string name;
    int classesConducted;
    int classesAttended;
    double requiredPercentage;

public:

    Subject() {
        name = "";
        classesConducted = 0;
        classesAttended = 0;
        requiredPercentage = 75.0;
    }

    Subject(string subjectName, double required = 75.0) {
        name = subjectName;
        classesConducted = 0;
        classesAttended = 0;
        requiredPercentage = required;
    }

    string getName() const {
        return name;
    }

    int getClassesConducted() const {
        return classesConducted;
    }

    int getClassesAttended() const {
        return classesAttended;
    }

    double getRequiredPercentage() const {
        return requiredPercentage;
    }

    void markPresent() {
        classesConducted++;
        classesAttended++;
    }

    void markAbsent() {
        classesConducted++;
    }

    double getAttendancePercentage() const {
        if (classesConducted == 0) {
            return 0.0;
        }

        return (static_cast<double>(classesAttended) /
                classesConducted) * 100.0;
    }

    int getClassesCanMiss() const {

        if (classesConducted == 0) {
            return 0;
        }

        double required = requiredPercentage / 100.0;

        if (getAttendancePercentage() < requiredPercentage) {
            return 0;
        }

        double maximum =
            (static_cast<double>(classesAttended) / required)
            - classesConducted;

        if (maximum < 0) {
            return 0;
        }

        return static_cast<int>(floor(maximum + 1e-9));
    }

    int getClassesNeededToRecover() const {

        if (classesConducted == 0) {
            return 0;
        }

        if (getAttendancePercentage() >= requiredPercentage) {
            return 0;
        }

        double required = requiredPercentage / 100.0;

        double requiredClasses =
            (required * classesConducted - classesAttended)
            / (1.0 - required);

        return static_cast<int>(ceil(requiredClasses - 1e-9));
    }

    void display() const {

        cout << "\n----------------------------------------\n";
        cout << "Subject: " << name << "\n";
        cout << "Classes Conducted : " << classesConducted << "\n";
        cout << "Classes Attended  : " << classesAttended << "\n";

        cout << fixed << setprecision(2);
        cout << "Attendance        : "
             << getAttendancePercentage() << "%\n";

        cout << "Required          : "
             << requiredPercentage << "%\n";

        cout << "----------------------------------------\n";
    }

    void save(ofstream& file) const {

        file << name << '\n';
        file << classesConducted << '\n';
        file << classesAttended << '\n';
        file << requiredPercentage << '\n';
    }

    void load(ifstream& file) {

        getline(file, name);

        file >> classesConducted;
        file >> classesAttended;
        file >> requiredPercentage;

        file.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

class Student {
private:
    string id;
    string name;
    vector<Subject> subjects;

public:

    Student() {
        id = "";
        name = "";
    }

    Student(string studentId, string studentName) {
        id = studentId;
        name = studentName;
    }

    string getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    vector<Subject>& getSubjects() {
    return subjects;
    }

    const vector<Subject>& getSubjects() const {
        return subjects;
    }

    void addSubject(string subjectName) {

        if (findSubject(subjectName) != -1) {
            cout << "\nSubject already exists.\n";
            return;
        }

        subjects.push_back(Subject(subjectName));

        cout << "\nSubject added successfully.\n";
    }

    int findSubject(string subjectName) const {

        for (int i = 0; i < static_cast<int>(subjects.size()); i++) {

            if (subjects[i].getName() == subjectName) {
                return i;
            }
        }

        return -1;
    }

    void removeSubject(string subjectName) {

        int index = findSubject(subjectName);

        if (index == -1) {
            cout << "\nSubject not found.\n";
            return;
        }

        subjects.erase(subjects.begin() + index);

        cout << "\nSubject removed successfully.\n";
    }

    void displaySubjects() const {

        if (subjects.empty()) {
            cout << "\nNo subjects added yet.\n";
            return;
        }

        cout << "\n========== " << name << "'s Subjects ==========\n";

        for (int i = 0; i < static_cast<int>(subjects.size()); i++) {

            cout << i + 1 << ". "
                 << subjects[i].getName()
                 << " - "
                 << fixed << setprecision(2)
                 << subjects[i].getAttendancePercentage()
                 << "%\n";
        }
    }

    void displayStudent() const {

        cout << "\n========================================\n";
        cout << "Student ID : " << id << "\n";
        cout << "Name       : " << name << "\n";
        cout << "========================================\n";

        if (subjects.empty()) {
            cout << "No subjects added.\n";
            return;
        }

        for (const Subject& subject : subjects) {
            subject.display();
        }
    }

    void save(ofstream& file) const {

        file << id << '\n';
        file << name << '\n';
        file << subjects.size() << '\n';

        for (const Subject& subject : subjects) {
            subject.save(file);
        }
    }

    void load(ifstream& file) {

        getline(file, id);
        getline(file, name);

        int subjectCount;
        file >> subjectCount;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        subjects.clear();

        for (int i = 0; i < subjectCount; i++) {

            Subject subject;
            subject.load(file);

            subjects.push_back(subject);
        }
    }
};

class AttendanceTracker {
private:

    vector<Student> students;

    const string filename = "attendance_data.txt";

public:

    void addStudent() {

        string id;
        string name;

        cout << "\nEnter student ID: ";
        getline(cin, id);

        if (findStudent(id) != -1) {
            cout << "\nStudent ID already exists.\n";
            return;
        }

        cout << "Enter student name: ";
        getline(cin, name);

        students.push_back(Student(id, name));

        saveData();

        cout << "\nStudent added successfully.\n";
    }

    int findStudent(string id) const {

        for (int i = 0; i < static_cast<int>(students.size()); i++) {

            if (students[i].getId() == id) {
                return i;
            }
        }

        return -1;
    }

    void viewStudents() const {

        if (students.empty()) {
            cout << "\nNo students found.\n";
            return;
        }

        cout << "\n============== STUDENTS ==============\n";

        for (int i = 0; i < static_cast<int>(students.size()); i++) {

            cout << i + 1
                 << ". "
                 << students[i].getName()
                 << " (ID: "
                 << students[i].getId()
                 << ")\n";
        }
    }

    void removeStudent() {

        string id;

        cout << "\nEnter student ID to remove: ";
        getline(cin, id);

        int index = findStudent(id);

        if (index == -1) {
            cout << "\nStudent not found.\n";
            return;
        }

        students.erase(students.begin() + index);

        saveData();

        cout << "\nStudent removed successfully.\n";
    }

    void addSubject() {

        string id;
        string subjectName;

        cout << "\nEnter student ID: ";
        getline(cin, id);

        int studentIndex = findStudent(id);

        if (studentIndex == -1) {
            cout << "\nStudent not found.\n";
            return;
        }

        cout << "Enter subject name: ";
        getline(cin, subjectName);

        students[studentIndex].addSubject(subjectName);

        saveData();
    }

    void removeSubject() {

        string id;
        string subjectName;

        cout << "\nEnter student ID: ";
        getline(cin, id);

        int studentIndex = findStudent(id);

        if (studentIndex == -1) {
            cout << "\nStudent not found.\n";
            return;
        }

        cout << "Enter subject name: ";
        getline(cin, subjectName);

        students[studentIndex].removeSubject(subjectName);

        saveData();
    }

    void markAttendance() {

        string id;
        string subjectName;

        cout << "\nEnter student ID: ";
        getline(cin, id);

        int studentIndex = findStudent(id);

        if (studentIndex == -1) {
            cout << "\nStudent not found.\n";
            return;
        }

        cout << "Enter subject name: ";
        getline(cin, subjectName);

        int subjectIndex =
            students[studentIndex].findSubject(subjectName);

        if (subjectIndex == -1) {
            cout << "\nSubject not found.\n";
            return;
        }

        cout << "\n1. Present\n";
        cout << "2. Absent\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        Subject& subject =
            students[studentIndex].getSubjects()[subjectIndex];

        if (choice == 1) {

            subject.markPresent();

            cout << "\nAttendance marked PRESENT.\n";

        } else if (choice == 2) {

            subject.markAbsent();

            cout << "\nAttendance marked ABSENT.\n";

        } else {

            cout << "\nInvalid choice.\n";
            return;
        }

        saveData();
    }

    void viewStudent() const {

        string id;

        cout << "\nEnter student ID: ";
        getline(cin, id);

        int index = findStudent(id);

        if (index == -1) {
            cout << "\nStudent not found.\n";
            return;
        }

        students[index].displayStudent();
    }

    void attendanceAnalysis() const {

        string id;
        string subjectName;

        cout << "\nEnter student ID: ";
        getline(cin, id);

        int studentIndex = findStudent(id);

        if (studentIndex == -1) {
            cout << "\nStudent not found.\n";
            return;
        }

        cout << "Enter subject name: ";
        getline(cin, subjectName);

        int subjectIndex =
            students[studentIndex].findSubject(subjectName);

        if (subjectIndex == -1) {
            cout << "\nSubject not found.\n";
            return;
        }

        const Subject& subject =
            students[studentIndex].getSubjects()[subjectIndex];

        double percentage =
            subject.getAttendancePercentage();

        cout << "\n========================================\n";
        cout << "Attendance Analysis\n";
        cout << "========================================\n";

        cout << "Student   : "
             << students[studentIndex].getName()
             << "\n";

        cout << "Subject   : "
             << subject.getName()
             << "\n";

        cout << fixed << setprecision(2);

        cout << "Attendance: "
             << percentage
             << "%\n";

        cout << "Required  : "
             << subject.getRequiredPercentage()
             << "%\n";

        if (percentage >= subject.getRequiredPercentage()) {

            int canMiss = subject.getClassesCanMiss();

            cout << "\nStatus: SAFE\n";
            cout << "You can miss approximately "
                 << canMiss
                 << " more class(es) while staying at or above "
                 << subject.getRequiredPercentage()
                 << "%.\n";

        } else {

            int needed =
                subject.getClassesNeededToRecover();

            cout << "\nStatus: BELOW REQUIRED ATTENDANCE\n";

            cout << "You need to attend the next "
                 << needed
                 << " consecutive class(es) to reach "
                 << subject.getRequiredPercentage()
                 << "%.\n";
        }

        cout << "========================================\n";
    }

    void saveData() const {

        ofstream file(filename);

        if (!file) {
            cout << "\nError: Could not save data.\n";
            return;
        }

        file << students.size() << '\n';

        for (const Student& student : students) {
            student.save(file);
        }

        file.close();
    }

    void loadData() {

        ifstream file(filename);

        if (!file) {
            return;
        }

        int studentCount;

        file >> studentCount;

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        students.clear();

        for (int i = 0; i < studentCount; i++) {

            Student student;

            student.load(file);

            students.push_back(student);
        }

        file.close();
    }

    void run() {

        loadData();

        while (true) {

            cout << "\n\n";
            cout << "========================================\n";
            cout << "       ATTENDANCE & LEAVE PLANNER\n";
            cout << "========================================\n";

            cout << "1. Add Student\n";
            cout << "2. View Students\n";
            cout << "3. Remove Student\n";
            cout << "4. Add Subject\n";
            cout << "5. Remove Subject\n";
            cout << "6. Mark Attendance\n";
            cout << "7. View Student Attendance\n";
            cout << "8. Attendance Analysis\n";
            cout << "9. Exit\n";

            cout << "\nEnter choice: ";

            int choice;
            cin >> choice;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {

                case 1:
                    addStudent();
                    break;

                case 2:
                    viewStudents();
                    break;

                case 3:
                    removeStudent();
                    break;

                case 4:
                    addSubject();
                    break;

                case 5:
                    removeSubject();
                    break;

                case 6:
                    markAttendance();
                    break;

                case 7:
                    viewStudent();
                    break;

                case 8:
                    attendanceAnalysis();
                    break;

                case 9:

                    saveData();

                    cout << "\nData saved successfully.\n";
                    cout << "Goodbye!\n";

                    return;

                default:
                    cout << "\nInvalid choice. Try again.\n";
            }
        }
    }
};

int main() {

    AttendanceTracker tracker;

    tracker.run();

    return 0;
}
