#include "AttendanceManager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

AttendanceManager::AttendanceManager() {
    students = fileManager.loadStudents();
    
    // Load config if exists
    double wAtt, wMissed, wCons;
    if (fileManager.loadConfig(wAtt, wMissed, wCons)) {
        riskAnalyzer.setWeights(wAtt, wMissed, wCons);
    }
    
    // Calculate initial risks
    calculateRisks();
}

AttendanceManager::~AttendanceManager() {
    // Save on exit
    fileManager.saveStudents(students);
}

int AttendanceManager::findStudentIndex(const std::string& id) const {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void AttendanceManager::addStudent(const std::string& id, const std::string& name, const std::string& dept, int sem) {
    if (findStudentIndex(id) != -1) {
        std::cout << "Error: Student with ID " << id << " already exists.\n";
        return;
    }
    std::cout << "Student added successfully.\n";
    students.push_back(Student(id, name, dept, sem));
    calculateRisks();
}

void AttendanceManager::updateStudent(const std::string& id, const std::string& name, const std::string& dept, int sem) {
    int idx = findStudentIndex(id);
    if (idx == -1) {
        std::cout << "Error: Student not found.\n";
        return;
    }
    students[idx].setName(name);
    students[idx].setDepartment(dept);
    students[idx].setSemester(sem);
    std::cout << "Student updated successfully.\n";
}

void AttendanceManager::searchStudent(const std::string& id) const {
    int idx = findStudentIndex(id);
    if (idx == -1) {
        std::cout << "Student not found.\n";
        return;
    }
    students[idx].displayCard();
    
    // Display optional failure probability
    double prob = riskAnalyzer.predictFailureProbability(students[idx].getRiskScore());
    std::cout << "ML Predicted Failure Probability: " << std::fixed << std::setprecision(1) << (prob * 100.0) << "%\n";
}

void AttendanceManager::markAttendance(const std::string& id, bool present) {
    int idx = findStudentIndex(id);
    if (idx == -1) {
        std::cout << "Student not found.\n";
        return;
    }
    
    students[idx].markAttendance(present);
    std::cout << "Attendance marked for " << students[idx].getName() << " (" << id << ").\n";
    calculateRisks();
}

void AttendanceManager::markDailyAttendanceForAll() {
    if (students.empty()) {
        std::cout << "No students in the database.\n";
        return;
    }
    
    std::cout << "\n--- Daily Attendance ---\n";
    for (auto& s : students) {
        char present;
        std::cout << "Is " << s.getName() << " (" << s.getId() << ") present? (y/n): ";
        std::cin >> present;
        bool isPresent = (present == 'y' || present == 'Y');
        s.markAttendance(isPresent);
    }
    std::cout << "Daily attendance marked successfully for all students.\n";
    calculateRisks();
}

void AttendanceManager::calculateRisks() {
    for (auto& s : students) {
        double score = riskAnalyzer.calculateRiskScore(s);
        s.setRiskScore(score);
        s.setRiskCategory(riskAnalyzer.classifyRiskLevel(score));
    }
}

void AttendanceManager::generateAttendanceReport() const {
    std::cout << "\n============================================\n";
    std::cout << "           ATTENDANCE REPORT\n";
    std::cout << "============================================\n";
    for (const auto& s : students) {
        std::cout << s.getId() << " - " << s.getName() << " | " 
                  << s.getAttendedClasses() << "/" << s.getTotalClasses() 
                  << " (" << std::fixed << std::setprecision(2) << s.calculateAttendancePercentage() << "%)\n";
    }
}

void AttendanceManager::generateHighRiskReport() const {
    std::cout << "\n============================================\n";
    std::cout << "         HIGH-RISK STUDENTS REPORT\n";
    std::cout << "============================================\n";
    bool found = false;
    for (const auto& s : students) {
        if (s.getRiskCategory() == "High Risk") {
            s.displayCard();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No high-risk students found. Great!\n";
    }
}

void AttendanceManager::sortStudentsByRiskScore() {
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        return a.getRiskScore() > b.getRiskScore(); // Descending, highest risk first
    });
    std::cout << "Students sorted by Risk Score.\n";
    generateAttendanceReport(); // Show ordered
}

void AttendanceManager::displayDashboard() const {
    double totalPercent = 0.0;
    int highRiskCount = 0;
    int warningCount = 0;
    int safeCount = 0;
    
    for (const auto& s : students) {
        totalPercent += s.calculateAttendancePercentage();
        if (s.getRiskCategory() == "High Risk") highRiskCount++;
        else if (s.getRiskCategory() == "Warning") warningCount++;
        else safeCount++;
    }
    
    double avgPercent = students.empty() ? 0.0 : totalPercent / students.size();
    
    std::cout << "\n============================================\n";
    std::cout << "             SYSTEM DASHBOARD\n";
    std::cout << "============================================\n";
    std::cout << "Total Students: " << students.size() << "\n";
    std::cout << "Average Attendance: " << std::fixed << std::setprecision(2) << avgPercent << "%\n";
    std::cout << "--------------------------------------------\n";
    std::cout << "[Safe]: " << safeCount << " students\n";
    std::cout << "[Warning]: " << warningCount << " students\n";
    std::cout << "[High Risk]: " << highRiskCount << " students\n";
    std::cout << "============================================\n";
}

void AttendanceManager::configureRiskWeights(double wAtt, double wMissed, double wCons) {
    riskAnalyzer.setWeights(wAtt, wMissed, wCons);
    fileManager.saveConfig(wAtt, wMissed, wCons);
    std::cout << "Risk weights updated and saved successfully.\n";
    calculateRisks();
}
