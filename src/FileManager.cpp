#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib> // For system()

FileManager::FileManager(std::string studentsFile, std::string configFile)
    : studentsFilePath(studentsFile), configFilePath(configFile) {
    initializeDirectories();
}

void FileManager::initializeDirectories() {
    // Basic fallback for Windows to ensure the data folder exists
    // (In a cross-platform system, we'd use more robust checks or <filesystem> if available)
    system("mkdir data 2> NUL");
}

bool FileManager::saveStudents(const std::vector<Student>& students) {
    std::ofstream outFile(studentsFilePath);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << studentsFilePath << std::endl;
        return false;
    }

    // Write header
    outFile << "ID,Name,Department,Semester,TotalClasses,AttendedClasses,ConsecutiveAbsences,RiskScore,RiskCategory,LastAttendanceDate\n";

    for (const auto& student : students) {
        outFile << student.getId() << ","
                << student.getName() << ","
                << student.getDepartment() << ","
                << student.getSemester() << ","
                << student.getTotalClasses() << ","
                << student.getAttendedClasses() << ","
                << student.getConsecutiveAbsences() << ","
                << student.getRiskScore() << ","
                << student.getRiskCategory() << ","
                << student.getLastAttendanceDate() << "\n";
    }

    outFile.close();
    return true;
}

std::vector<Student> FileManager::loadStudents() {
    std::vector<Student> students;
    std::ifstream inFile(studentsFilePath);
    
    if (!inFile.is_open()) {
        // First run, file might not exist
        return students;
    }

    std::string line;
    // Skip header
    std::getline(inFile, line);

    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string item;
        
        std::string id, name, dept, semStr, totalStr, attendedStr, consStr, scoreStr, category, lastDate;
        
        std::getline(ss, id, ',');
        std::getline(ss, name, ',');
        std::getline(ss, dept, ',');
        std::getline(ss, semStr, ',');
        std::getline(ss, totalStr, ',');
        std::getline(ss, attendedStr, ',');
        std::getline(ss, consStr, ',');
        std::getline(ss, scoreStr, ',');
        std::getline(ss, category, ',');
        std::getline(ss, lastDate, ',');

        try {
            int sem = std::stoi(semStr);
            int total = std::stoi(totalStr);
            int attended = std::stoi(attendedStr);
            int cons = std::stoi(consStr);
            double score = std::stod(scoreStr);
            
            Student s(id, name, dept, sem, total, attended);
            s.setConsecutiveAbsences(cons);
            s.setRiskScore(score);
            s.setRiskCategory(category);
            s.setLastAttendanceDate(lastDate);
            students.push_back(s);
        } catch (const std::exception& e) {
            std::cerr << "Error parsing line: " << line << " (" << e.what() << ")\n";
        }
    }

    inFile.close();
    return students;
}

bool FileManager::saveConfig(double attendanceWeight, double missedWeight, double consecutiveWeight) {
    std::ofstream outFile(configFilePath);
    if (!outFile.is_open()) {
        std::cerr << "Error writing config file." << std::endl;
        return false;
    }
    outFile << "attendance_weight=" << attendanceWeight << "\n";
    outFile << "missed_classes_weight=" << missedWeight << "\n";
    outFile << "consecutive_absent_days_weight=" << consecutiveWeight << "\n";
    return true;
}

bool FileManager::loadConfig(double& attendanceWeight, double& missedWeight, double& consecutiveWeight) {
    std::ifstream inFile(configFilePath);
    if (!inFile.is_open()) {
        return false;
    }
    std::string line;
    while(std::getline(inFile, line)) {
        size_t pos = line.find("=");
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string valStr = line.substr(pos + 1);
            try {
                double val = std::stod(valStr);
                if (key == "attendance_weight") attendanceWeight = val;
                else if (key == "missed_classes_weight") missedWeight = val;
                else if (key == "consecutive_absent_days_weight") consecutiveWeight = val;
            } catch(...) {}
        }
    }
    return true;
}

void FileManager::logAttendance(const std::string& studentId, const std::string& studentName, const std::string& date, const std::string& time) {
    std::string logPath = "data/attendance.csv";
    std::ofstream outFile(logPath, std::ios::app);
    if (!outFile.is_open()) {
        std::cerr << "Error writing to attendance log: " << logPath << std::endl;
        return;
    }
    
    // Write header if empty
    std::ifstream inFile(logPath);
    if (inFile.peek() == std::ifstream::traits_type::eof()) {
        outFile << "Date,Time,StudentID,StudentName\n";
    }
    inFile.close();
    
    outFile << date << "," << time << "," << studentId << "," << studentName << "\n";
    outFile.close();
}
