#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

// Zackary Garrett
// Project 2

using namespace std;

// Structure to store course information
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// Node used to store a course in the tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Binary search tree for managing courses
class BinarySearchTree {
private:
    Node* root;

    // Insert a course into the correct location
    Node* insertNode(Node* node, Course course) {
        if (node == nullptr) {
            return new Node(course);
        }

        if (course.courseNumber < node->course.courseNumber) {
            node->left = insertNode(node->left, course);
        }
        else if (course.courseNumber > node->course.courseNumber) {
            node->right = insertNode(node->right, course);
        }

        return node;
    }

    // Free memory used by the tree
    void deleteTree(Node* node) {
        if (node != nullptr) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

    // Print courses in alphanumeric order
    void printInOrder(Node* node) {
        if (node != nullptr) {
            printInOrder(node->left);

            cout << node->course.courseNumber << ", "
                << node->course.courseName << endl;

            printInOrder(node->right);
        }
    }

    // Search the tree for a specific course
    Node* searchNode(Node* node, string courseNumber) {
        if (node == nullptr) {
            return nullptr;
        }

        if (courseNumber == node->course.courseNumber) {
            return node;
        }

        if (courseNumber < node->course.courseNumber) {
            return searchNode(node->left, courseNumber);
        }

        return searchNode(node->right, courseNumber);
    }

public:
    // Initialize an empty tree
    BinarySearchTree() {
        root = nullptr;
    }

    // Destructor
    ~BinarySearchTree() {
        deleteTree(root);
    }

    // Insert a new course
    void insert(Course course) {
        root = insertNode(root, course);
    }

    // Clear all courses from the tree
    void clear() {
        deleteTree(root);
        root = nullptr;
    }

    // Display the sorted course list
    void printCourseList() {
        printInOrder(root);
    }

    // Display course information and prerequisites
    void printCourse(string courseNumber) {
        Node* node = searchNode(root, courseNumber);

        // Check if the courseexists
        if (node == nullptr) {
            cout << "Error: Course not found." << endl;
            return;
        }

        cout << node->course.courseNumber << ", "
            << node->course.courseName << endl;

        //Checks if the course has prerequisites
        if (node->course.prerequisites.empty()) {
            cout << "Prerequisites: None" << endl;
        }
        else {
            cout << "Prerequisites:" << endl;

            for (const string& prerequisite : node->course.prerequisites) {
                Node* prerequisiteNode = searchNode(root, prerequisite);

                if (prerequisiteNode != nullptr) {
                    cout << prerequisiteNode->course.courseNumber << ", "
                        << prerequisiteNode->course.courseName << endl;
                }
            }
        }
    }
};

// load course information from the csv file
bool loadCourses(string fileName, BinarySearchTree& tree) {
    ifstream file(fileName);

    //Checks if the file opened correctly
    if (!file.is_open()) {
        cout << "Error: Unable to open file." << endl;
        return false;
    }

    string line;
    vector<Course> courses;

    // Reads each line from the file
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string token;
        Course course;

        // Read the course number and name
        getline(ss, course.courseNumber, ',');
        getline(ss, course.courseName, ',');

        // Validate required course information
        if (course.courseNumber.empty() || course.courseName.empty()) {
            cout << "Error: Invalid course information." << endl;
            return false;
        }

        // Reads any prerequisites
        while (getline(ss, token, ',')) {
            if (!token.empty()) {
                course.prerequisites.push_back(token);
            }
        }

        courses.push_back(course);
    }

    file.close();

    if (courses.empty()) {
        cout << "Error: No courses found." << endl;
        return false;
    }

    // Verify if prerequisite exists
    for (const Course& course : courses) {
        for (const string& prerequisite : course.prerequisites) {
            bool found = false;

            for (const Course& existingCourse : courses) {
                if (existingCourse.courseNumber == prerequisite) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Error: Invalid prerequisite "
                    << prerequisite << endl;
                return false;
            }
        }
    }

    tree.clear();

    // Insert validated courses into the tree
    for (const Course& course : courses) {
        tree.insert(course);
    }

    cout << "Course data loaded successfully." << endl;
    return true;
}

// Main function to run the course planner
int main() {
    BinarySearchTree tree;
    string fileName;
    string choice;
    bool dataLoaded = false;

    cout << "Welcome to the course planner." << endl;

    while (choice != "9") {
        cout << "\n1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;

        cout << "\nWhat would you like to do? ";
        if (!getline(cin, choice)) {
            break;
        }

        if (choice == "1") {
            cout << "Enter the file name: ";
            getline(cin, fileName);

            if (loadCourses(fileName, tree)) {
                dataLoaded = true;
            }
        }
        else if (choice == "2") {
            if (!dataLoaded) {
                cout << "Please load course data first." << endl;
            }
            else {
                cout << "\nHere is a sample schedule:\n" << endl;
                tree.printCourseList();
            }
        }
        else if (choice == "3") {
            if (!dataLoaded) {
                cout << "Please load course data first." << endl;
            }
            else {
                string courseNumber;

                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);

                // Convert input to uppercase
                transform(courseNumber.begin(), courseNumber.end(),
                    courseNumber.begin(),
                    [](unsigned char c) { return toupper(c); });

                tree.printCourse(courseNumber);
            }
        }
        else if (choice == "9") {
            cout << "Thank you for using the course planner!" << endl;
        }
        else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}