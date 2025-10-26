#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

// Course structure
struct Course {
    std::string courseNumber;
    std::string courseTitle;
    std::vector<std::string> prerequisites;
};

// CourseManager class
class CourseManager {
private:
    std::unordered_map<std::string, Course> courseTable;
    bool isDataLoaded = false;

public:
    // Getters
    bool getIsDataLoaded() const { return isDataLoaded; }
    const std::unordered_map<std::string, Course>& getCourseTable() const { return courseTable; }

    // Data management
    void loadCourseData(const std::string& filename);

    // Display functions
    void printCourseList() const;
    void printCourseInfo(const std::string& courseNumber) const;
};

// FileHandler functionality (integrated into CourseManager)
std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");

    if (start == std::string::npos) {
        return "";
    }

    return str.substr(start, end - start + 1);
}

std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

void validatePrerequisites(std::unordered_map<std::string, Course>& courseTable) {
    bool allPrerequisitesValid = true;

    for (const auto& pair : courseTable) {
        const std::string& currentCourseNumber = pair.first;
        const Course& currentCourse = pair.second;

        for (const std::string& prereq : currentCourse.prerequisites) {
            if (courseTable.find(prereq) == courseTable.end()) {
                std::cout << "Warning: Prerequisite '" << prereq
                    << "' for course '" << currentCourseNumber
                    << "' is not a valid course." << std::endl;
                allPrerequisitesValid = false;
            }
        }
    }

    if (allPrerequisitesValid) {
        std::cout << "All prerequisites validated successfully." << std::endl;
    }
}

std::unordered_map<std::string, Course> loadCourses(const std::string& filename) {
    std::unordered_map<std::string, Course> courseTable;

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file '" << filename << "'." << std::endl;
        return courseTable;
    }

    std::string line;
    int lineCount = 0;

    while (std::getline(file, line)) {
        lineCount++;

        if (line.empty()) {
            continue;
        }

        std::vector<std::string> tokens = split(line, ',');

        if (tokens.size() < 2) {
            std::cout << "Warning: Invalid line format at line " << lineCount
                << ". Expected at least 2 fields, found " << tokens.size() << std::endl;
            continue;
        }

        std::string courseNumber = tokens[0];
        std::string courseTitle = tokens[1];

        Course newCourse;
        newCourse.courseNumber = courseNumber;
        newCourse.courseTitle = courseTitle;

        for (size_t i = 2; i < tokens.size(); i++) {
            if (!tokens[i].empty()) {
                newCourse.prerequisites.push_back(tokens[i]);
            }
        }

        courseTable[courseNumber] = newCourse;
    }

    file.close();

    validatePrerequisites(courseTable);

    return courseTable;
}

void CourseManager::loadCourseData(const std::string& filename) {
    courseTable = loadCourses(filename);
    if (!courseTable.empty()) {
        isDataLoaded = true;
        std::cout << "Data loaded successfully. " << courseTable.size()
            << " courses processed." << std::endl;
    }
    else {
        isDataLoaded = false;
        std::cout << "Error: Failed to load data or file is empty." << std::endl;
    }
}

void CourseManager::printCourseList() const {
    if (!isDataLoaded || courseTable.empty()) {
        std::cout << "No courses loaded." << std::endl;
        return;
    }

    std::vector<std::string> keys;
    for (const auto& pair : courseTable) {
        keys.push_back(pair.first);
    }

    std::sort(keys.begin(), keys.end());

    std::cout << "\nHere is a sample schedule (alphanumeric order):" << std::endl;
    std::cout << "=================================================" << std::endl;

    for (const std::string& key : keys) {
        const Course& course = courseTable.at(key);
        std::cout << course.courseNumber << ", " << course.courseTitle << std::endl;
    }

    std::cout << "=================================================" << std::endl;
    std::cout << "Total courses: " << keys.size() << std::endl;
}

void CourseManager::printCourseInfo(const std::string& courseNumber) const {
    if (!isDataLoaded) {
        std::cout << "Error: Please load data first." << std::endl;
        return;
    }

    auto it = courseTable.find(courseNumber);
    if (it != courseTable.end()) {
        const Course& course = it->second;

        std::cout << "\nCourse Information:" << std::endl;
        std::cout << "===================" << std::endl;
        std::cout << "Course Number: " << course.courseNumber << std::endl;
        std::cout << "Course Title: " << course.courseTitle << std::endl;

        if (!course.prerequisites.empty()) {
            std::cout << "Prerequisites: ";
            for (size_t i = 0; i < course.prerequisites.size(); i++) {
                std::cout << course.prerequisites[i];
                if (i < course.prerequisites.size() - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;

            std::cout << "Prerequisite Details:" << std::endl;
            for (const std::string& prereq : course.prerequisites) {
                auto prereqIt = courseTable.find(prereq);
                if (prereqIt != courseTable.end()) {
                    std::cout << "  - " << prereq << ": " << prereqIt->second.courseTitle << std::endl;
                }
            }
        }
        else {
            std::cout << "Prerequisites: None" << std::endl;
        }
        std::cout << "===================" << std::endl;
    }
    else {
        std::cout << "Course '" << courseNumber << "' not found." << std::endl;
    }
}

// Menu class
class Menu {
private:
    CourseManager courseManager;

    void displayMenu() const {
        std::cout << "\nABCU Course Information System" << std::endl;
        std::cout << "===============================" << std::endl;
        std::cout << "1. Load Data Structure" << std::endl;
        std::cout << "2. Print Course List" << std::endl;
        std::cout << "3. Print Course Information" << std::endl;
        std::cout << "9. Exit Program" << std::endl;
        std::cout << "Enter your selection: ";
    }

    void handleLoadData() {
        std::string filename;
        std::cout << "Enter the filename containing course data: ";
        std::cin >> filename;
        courseManager.loadCourseData(filename);
    }

    void handlePrintCourseList() {
        if (courseManager.getIsDataLoaded()) {
            courseManager.printCourseList();
        }
        else {
            std::cout << "Error: Please load data first (Option 1)." << std::endl;
        }
    }

    void handlePrintCourseInfo() {
        if (courseManager.getIsDataLoaded()) {
            std::string courseNumber;
            std::cout << "Enter course number: ";
            std::cin >> courseNumber;
            courseManager.printCourseInfo(courseNumber);
        }
        else {
            std::cout << "Error: Please load data first (Option 1)." << std::endl;
        }
    }

public:
    void run() {
        std::string userInput;

        std::cout << "Welcome to ABCU Advising System!" << std::endl;

        while (true) {
            displayMenu();
            std::cin >> userInput;

            if (userInput == "1") {
                handleLoadData();
            }
            else if (userInput == "2") {
                handlePrintCourseList();
            }
            else if (userInput == "3") {
                handlePrintCourseInfo();
            }
            else if (userInput == "9") {
                std::cout << "Thank you for using ABCU Advising System!" << std::endl;
                break;
            }
            else {
                std::cout << "Invalid selection. Please try again." << std::endl;
            }
        }
    }
};

// Main function
int main() {
    Menu menu;
    menu.run();
    return 0;
}