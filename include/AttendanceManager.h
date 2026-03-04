#ifndef ATTENDANCEMANAGER_H
#define ATTENDANCEMANAGER_H

#include "Student.h"
#include "FileManager.h"
#include "RiskAnalyzer.h"
#include <vector>
#include <string>

class AttendanceManager {
private:
    std::vector<Student> students;
    FileManager fileManager;
    RiskAnalyzer riskAnalyzer;

    int findStudentIndex(const std::string& id) const;

public:
    AttendanceManager();
    ~AttendanceManager();

    void addStudent(const std::string& id, const std::string& name, const std::string& dept, int sem);
    void updateStudent(const std::string& id, const std::string& name, const std::string& dept, int sem);
    void searchStudent(const std::string& id) const;
    const std::vector<Student>& getStudents() const { return students; }
    Student* getStudentById(const std::string& id) { 
        for (auto& s : students) {
            if (s.getId() == id) return &s;
        }
        return nullptr;
    }

    void markAttendance(const std::string& id, bool present);
    void markDailyAttendanceForAll(); // Interactively mark for all
    
    void calculateRisks(); // Calculate risk for all students
    void generateAttendanceReport() const;
    void generateHighRiskReport() const;
    void sortStudentsByRiskScore();
    void displayDashboard() const;
    
    void configureRiskWeights(double wAtt, double wMissed, double wCons);
};

#endif // ATTENDANCEMANAGER_H
