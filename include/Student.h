#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

class Student {
private:
    std::string id;
    std::string name;
    std::string department;
    int semester;
    int totalClasses;
    int attendedClasses;
    int consecutiveAbsences;
    double riskScore;
    std::string riskCategory;
    std::string lastAttendanceDate;

public:
    Student(std::string id, std::string name, std::string dept, int sem, int total = 0, int attended = 0);

    // Getters
    std::string getId() const;
    std::string getName() const;
    std::string getDepartment() const;
    int getSemester() const;
    int getTotalClasses() const;
    int getAttendedClasses() const;
    int getConsecutiveAbsences() const;
    double getRiskScore() const;
    std::string getRiskCategory() const;
    std::string getLastAttendanceDate() const;

    // Setters
    void setName(const std::string& n);
    void setDepartment(const std::string& dept);
    void setSemester(int sem);
    void setTotalClasses(int total);
    void setAttendedClasses(int attended);
    void setConsecutiveAbsences(int cons);
    void setRiskScore(double score);
    void setRiskCategory(const std::string& category);
    void setLastAttendanceDate(const std::string& date);

    // Business Logic
    void markAttendance(bool present);
    double calculateAttendancePercentage() const;
    void displayCard() const;
};

#endif // STUDENT_H
