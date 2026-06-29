//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Oscar Segovia Reyes
// Version     : 1.0
// Description : CS 300 Project Two - ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Course object stores one course record from the file.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    Course() {
        courseNumber = "";
        courseTitle = "";
    }
};

// Node object used by the binary search tree.
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node() {
        left = nullptr;
        right = nullptr;
    }

    Node(Course aCourse) : Node() {
        course = aCourse;
    }
};

// Trim spaces from the beginning and end of a string.
string trim(string text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    size_t last = text.find_last_not_of(" \t\r\n");

    if (first == string::npos || last == string::npos) {
        return "";
    }

    return text.substr(first, last - first + 1);
}

// Convert a string to uppercase so course searches are not case sensitive.
string toUpperCase(string text) {
    transform(text.begin(), text.end(), text.begin(), ::toupper);
    return text;
}

// Split a line from the file by commas.
vector<string> splitLine(string line) {
    vector<string> fields;
    string field;
    stringstream stream(line);

    while (getline(stream, field, ',')) {
        fields.push_back(trim(field));
    }

    return fields;
}

// Binary search tree stores and organizes Course objects by course number.
class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void deleteTree(Node* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();
    void Insert(Course course);
    Course Search(string courseNumber);
    void InOrder();
    void Clear();
    bool IsEmpty();
};

BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

BinarySearchTree::~BinarySearchTree() {
    deleteTree(root);
}

// Recursively delete each node to prevent memory leaks.
void BinarySearchTree::deleteTree(Node* node) {
    if (node != nullptr) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}

// Clear the whole tree when the user reloads a file.
void BinarySearchTree::Clear() {
    deleteTree(root);
    root = nullptr;
}

bool BinarySearchTree::IsEmpty() {
    return root == nullptr;
}

// Insert a course into the tree.
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}

// Recursive helper function for inserting a course.
void BinarySearchTree::addNode(Node* node, Course course) {
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            addNode(node->left, course);
        }
    }
    else if (course.courseNumber > node->course.courseNumber) {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            addNode(node->right, course);
        }
    }
    else {
        node->course = course;
    }
}

// Search the tree for a course number.
Course BinarySearchTree::Search(string courseNumber) {
    Node* current = root;
    courseNumber = toUpperCase(trim(courseNumber));

    while (current != nullptr) {
        if (courseNumber == current->course.courseNumber) {
            return current->course;
        }
        else if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    Course emptyCourse;
    return emptyCourse;
}

// Print all courses in sorted order.
void BinarySearchTree::InOrder() {
    inOrder(root);
}

// In-order traversal prints the tree from lowest to highest course number.
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
        inOrder(node->right);
    }
}

// Check if a course number exists in a list of course numbers.
bool courseExists(vector<string> courseNumbers, string courseNumber) {
    courseNumber = toUpperCase(trim(courseNumber));

    for (string number : courseNumbers) {
        if (number == courseNumber) {
            return true;
        }
    }

    return false;
}

// Read the file, validate the data, and load courses into the tree.
bool loadCourses(string fileName, BinarySearchTree& courseTree) {
    ifstream inputFile(fileName);
    string line;
    vector<string> fileLines;
    vector<string> courseNumbers;

    if (!inputFile.is_open()) {
        cout << "Error: The file could not be opened. Please check the file name and try again." << endl;
        return false;
    }

    // First pass stores valid lines and collects course numbers for prerequisite checking.
    while (getline(inputFile, line)) {
        line = trim(line);

        if (line.empty()) {
            continue;
        }

        vector<string> fields = splitLine(line);

        if (fields.size() < 2) {
            cout << "Error: Each course line must include a course number and course title." << endl;
            inputFile.close();
            return false;
        }

        if (fields[0].empty() || fields[1].empty()) {
            cout << "Error: A course number or course title is missing in the file." << endl;
            inputFile.close();
            return false;
        }

        string courseNumber = toUpperCase(fields[0]);

        if (courseExists(courseNumbers, courseNumber)) {
            cout << "Error: Duplicate course found in the file: " << courseNumber << endl;
            inputFile.close();
            return false;
        }

        fileLines.push_back(line);
        courseNumbers.push_back(courseNumber);
    }

    inputFile.close();

    if (fileLines.empty()) {
        cout << "Error: The file did not contain any course data." << endl;
        return false;
    }

    // Validate that every prerequisite is also listed as a course.
    for (string storedLine : fileLines) {
        vector<string> fields = splitLine(storedLine);

        for (unsigned int i = 2; i < fields.size(); ++i) {
            string prerequisite = toUpperCase(fields[i]);

            if (!prerequisite.empty() && !courseExists(courseNumbers, prerequisite)) {
                cout << "Error: Prerequisite " << prerequisite << " is not listed as a course in the file." << endl;
                return false;
            }
        }
    }

    // The file passed validation, so clear old data and load the tree.
    courseTree.Clear();

    for (string storedLine : fileLines) {
        vector<string> fields = splitLine(storedLine);

        Course course;
        course.courseNumber = toUpperCase(fields[0]);
        course.courseTitle = fields[1];

        for (unsigned int i = 2; i < fields.size(); ++i) {
            string prerequisite = toUpperCase(fields[i]);

            if (!prerequisite.empty()) {
                course.prerequisites.push_back(prerequisite);
            }
        }

        courseTree.Insert(course);
    }

    cout << "Course data loaded successfully." << endl;
    return true;
}

// Print a single course with prerequisite numbers and titles.
void printCourseInformation(BinarySearchTree& courseTree) {
    string requestedCourse;

    if (courseTree.IsEmpty()) {
        cout << "Error: Course data must be loaded before using this option." << endl;
        return;
    }

    cout << "What course do you want to know about? ";
    cin >> requestedCourse;

    Course course = courseTree.Search(requestedCourse);

    if (course.courseNumber.empty()) {
        cout << "Error: Course " << toUpperCase(requestedCourse) << " was not found." << endl;
        return;
    }

    cout << endl;
    cout << course.courseNumber << ", " << course.courseTitle << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites:" << endl;

        for (string prerequisiteNumber : course.prerequisites) {
            Course prerequisite = courseTree.Search(prerequisiteNumber);

            if (!prerequisite.courseNumber.empty()) {
                cout << prerequisite.courseNumber << ", " << prerequisite.courseTitle << endl;
            }
            else {
                cout << prerequisiteNumber << endl;
            }
        }
    }
}

// Display the menu required by the assignment.
void displayMenu() {
    cout << endl;
    cout << "Welcome to the course planner." << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << "What would you like to do? ";
}

int main() {
    BinarySearchTree courseTree;
    string fileName;
    int choice = 0;

    while (choice != 9) {
        displayMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error: Please enter a number from the menu." << endl;
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Enter the file name: ";
            cin >> fileName;
            loadCourses(fileName, courseTree);
            break;

        case 2:
            if (courseTree.IsEmpty()) {
                cout << "Error: Course data must be loaded before using this option." << endl;
            }
            else {
                cout << endl;
                cout << "Here is a sample schedule:" << endl;
                cout << endl;
                courseTree.InOrder();
            }
            break;

        case 3:
            printCourseInformation(courseTree);
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    return 0;
}
