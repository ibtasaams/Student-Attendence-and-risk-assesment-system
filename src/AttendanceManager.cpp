#include "AttendanceManager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <ctime>

// Helper functions for date/time
std::string getCurrentDate() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    char buffer[12];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", local_time);
    return std::string(buffer);
}

std::string getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    char buffer[10];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", local_time);
    return std::string(buffer);
}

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
    
    std::string today = getCurrentDate();
    if (present && students[idx].getLastAttendanceDate() == today) {
        std::cout << "Attendance already marked for " << students[idx].getName() << " today.\n";
        return;
    }

    students[idx].markAttendance(present);
    if (present) {
        students[idx].setLastAttendanceDate(today);
        fileManager.logAttendance(id, students[idx].getName(), today, getCurrentTime());
    }

    calculateRisks();

    if (present) {
        std::cout << "[✔] Attendance Marked for: " << students[idx].getName() << "\n";
        std::cout << "Attendance: " << std::fixed << std::setprecision(0) << students[idx].calculateAttendancePercentage() << "%\n";
        std::cout << "Risk Level: " << students[idx].getRiskCategory() << "\n\n";
    } else {
        std::cout << "Absent marked for " << students[idx].getName() << " (" << id << ").\n";
    }
}

void AttendanceManager::markDailyAttendanceForAll() {
    if (students.empty()) {
        std::cout << "No students in the database.\n";
        return;
    }
    
    std::string today = getCurrentDate();
    std::string timeNow = getCurrentTime();

    std::cout << "\n--- Daily Attendance ---\n";
    for (auto& s : students) {
        if (s.getLastAttendanceDate() == today) {
            std::cout << "Skipping " << s.getName() << " (" << s.getId() << ") - already marked today.\n";
            continue;
        }

        char present;
        std::cout << "Is " << s.getName() << " (" << s.getId() << ") present? (y/n): ";
        std::cin >> present;
        bool isPresent = (present == 'y' || present == 'Y');
        
        s.markAttendance(isPresent);
        if (isPresent) {
            s.setLastAttendanceDate(today);
            fileManager.logAttendance(s.getId(), s.getName(), today, timeNow);
        }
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
