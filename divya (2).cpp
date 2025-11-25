#include <iostream>
#include <iomanip>
#include <ctime>
#include <string>
#include <conio.h>
using namespace std;

// Get current date
time_t now = time(0);
#pragma warning(suppress : 4996)
tm* ltm = localtime(&now);
int cday = ltm->tm_mday;
int cmonth = 1 + ltm->tm_mon;
int cyear = 1900 + ltm->tm_year;

class calender {
public:
    int day, month, year, weekday;
    calender() { day = month = year = weekday = 0; }

    bool checkLeapYear(int year) {
        return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    }

    void line() {
        cout << "--------------------------------\n";
    }

    string monthname(int month) {
        string months[] = { "", "January", "February", "March", "April", "May", "June",
                            "July", "August", "September", "October", "November", "December" };
        return months[month];
    }

    int calculatingmonth(int month, int year) {
        if (month == 2) return checkLeapYear(year) ? 29 : 28;
        else if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
        else return 31;
    }

    int calculatingWeekDay(int year) {
        int weekday = 0;
        for (int y = 1900; y < year; y++) {
            weekday += checkLeapYear(y) ? 366 : 365;
        }
        return weekday % 7;
    }

    int calculatingday(int month, int year, int weekday) {
        int temp = weekday;
        for (int i = 1; i < month; i++) temp += calculatingmonth(i, year);
        return temp % 7;
    }

    void showMonth(int month, int year) {
        if (month < 1 || month > 12 || year < 1900) {
            cout << "Invalid Month or Year.\n";
            return;
        }
        int days = 1;
        line();
        cout << "|" << setw(18) << monthname(month) << "    " << year << "    |\n";
        line();
        cout << "|   M   T   W   T   F   S   S  |\n";
        line();
        cout << " ";

        int startWeek = calculatingday(month, year, calculatingWeekDay(year));
        for (int i = 0; i < startWeek; i++) cout << setw(4) << " ";

        while (days <= calculatingmonth(month, year)) {
            cout << setw(4) << days;
            if (days == cday && year == cyear && month == cmonth) cout << "*";
            days++;
            if ((days + startWeek - 1) % 7 == 0) cout << endl << " ";
        }
        cout << endl;
        line();
    }

    void printLeapYears(int from, int to) {
        for (int i = from; i <= to; i++) {
            if (checkLeapYear(i)) cout << i << " ";
            if (i % 20 == 0) cout << endl;
        }
    }
};

// Event class
class Event {
public:
    string title, description, location;
    int day, month, year;
    Event* left, * right, * parent;
    Event() : title(""), description(""), location(""), day(0), month(0), year(0),
        left(NULL), right(NULL), parent(NULL) {};
};

// Create new event node
Event* newEvent(string title, string description, int day, int month, int year, string location) {
    Event* newNode = new Event();
    newNode->title = title;
    newNode->description = description;
    newNode->location = location;
    newNode->day = day;
    newNode->month = month;
    newNode->year = year;
    return newNode;
}

// Input event
Event* eventData() {
    string title, description, location;
    int day, month, year;
    cout << "Enter the Title: "; cin >> ws; getline(cin, title);
    cout << "Enter the Description: "; cin >> ws; getline(cin, description);
    cout << "Enter the Location: "; cin >> ws; getline(cin, location);
    cout << "Enter the Day: "; cin >> day;
    cout << "Enter the Month: "; cin >> month;
    cout << "Enter the Year: "; cin >> year;
    return newEvent(title, description, day, month, year, location);
}

// BST insertion
Event* binarySearchTree(Event* root, Event* newNode) {
    if (!root) return newNode;
    if (newNode->year < root->year || (newNode->year == root->year && newNode->month < root->month) ||
        (newNode->year == root->year && newNode->month == root->month && newNode->day < root->day))
        root->left = binarySearchTree(root->left, newNode);
    else
        root->right = binarySearchTree(root->right, newNode);
    return root;
}

// Minimum node in BST
Event* minValueNode(Event* root) {
    Event* current = root;
    while (current && current->left != NULL) current = current->left;
    return current;
}

// Delete event
Event* deleteEvent(Event* root, int day, int month, int year) {
    if (!root) return root;
    if (year < root->year) root->left = deleteEvent(root->left, day, month, year);
    else if (year > root->year) root->right = deleteEvent(root->right, day, month, year);
    else if (month < root->month) root->left = deleteEvent(root->left, day, month, year);
    else if (month > root->month) root->right = deleteEvent(root->right, day, month, year);
    else if (day < root->day) root->left = deleteEvent(root->left, day, month, year);
    else if (day > root->day) root->right = deleteEvent(root->right, day, month, year);
    else {
        if (!root->left) { Event* temp = root->right; delete root; return temp; }
        else if (!root->right) { Event* temp = root->left; delete root; return temp; }
        Event* temp = minValueNode(root->right);
        root->day = temp->day; root->month = temp->month; root->year = temp->year;
        root->title = temp->title; root->description = temp->description; root->location = temp->location;
        root->right = deleteEvent(root->right, temp->day, temp->month, temp->year);
    }
    return root;
}

// Main function
int main() {
    calender obj;
    Event* root = NULL;
    int choice;
    do {
        system("cls");
        cout << "Calender Menu\n";
        cout << "1. Current Date\n2. Show Months\n3. Selected Date\n4. Add Event\n5. Delete Event\n8. Exit\n";
        cout << "Enter choice: "; cin >> choice;
        switch (choice) {
        case 1:
            cout << "Current Date: " << obj.monthname(cmonth) << " " << cday << ", " << cyear << endl;
            _getch(); break;
        case 2: {
            int year; cout << "Enter year: "; cin >> year;
            for (int i = 1; i <= 12; i++) obj.showMonth(i, year);
            _getch(); break;
        }
        case 3:
            int month, year;
            cout << "Enter year: "; cin >> year;
            cout << "Enter month: "; cin >> month;
            obj.showMonth(month, year);
            _getch(); break;
        case 4: root = binarySearchTree(root, eventData()); break;
        case 5:
            int d, m, y;
            cout << "Enter day, month, year to delete: "; cin >> d >> m >> y;
            root = deleteEvent(root, d, m, y); break;
        case 8: break;
        default: cout << "Invalid input\n"; break;
        }
    } while (choice != 8);
    return 0;
}
