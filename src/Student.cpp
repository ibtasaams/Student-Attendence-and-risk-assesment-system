#include "Student.h"
#include <iomanip>

Student::Student(std::string id, std::string name, std::string dept, int sem, int total, int attended)
    : id(id), name(name), department(dept), semester(sem), totalClasses(total), attendedClasses(attended), consecutiveAbsences(0), riskScore(0.0), riskCategory("Safe"), lastAttendanceDate("") {}

std::string Student::getId() const { return id; }
std::string Student::getName() const { return name; }
std::string Student::getDepartment() const { return department; }
int Student::getSemester() const { return semester; }
int Student::getTotalClasses() const { return totalClasses; }
int Student::getAttendedClasses() const { return attendedClasses; }
int Student::getConsecutiveAbsences() const { return consecutiveAbsences; }
double Student::getRiskScore() const { return riskScore; }
std::string Student::getRiskCategory() const { return riskCategory; }
std::string Student::getLastAttendanceDate() const { return lastAttendanceDate; }

void Student::setName(const std::string& n) { name = n; }
void Student::setDepartment(const std::string& dept) { department = dept; }
void Student::setSemester(int sem) { semester = sem; }
void Student::setTotalClasses(int total) { totalClasses = total; }
void Student::setAttendedClasses(int attended) { attendedClasses = attended; }
void Student::setConsecutiveAbsences(int cons) { consecutiveAbsences = cons; }
void Student::setRiskScore(double score) { riskScore = score; }
void Student::setRiskCategory(const std::string& category) { riskCategory = category; }
void Student::setLastAttendanceDate(const std::string& date) { lastAttendanceDate = date; }

void Student::markAttendance(bool present) {
    totalClasses++;
    if (present) {
        attendedClasses++;
        consecutiveAbsences = 0;
    } else {
        consecutiveAbsences++;
    }
}

double Student::calculateAttendancePercentage() const {
    if (totalClasses == 0) return 100.0; // Default if no classes held
    return (static_cast<double>(attendedClasses) / totalClasses) * 100.0;
}

void Student::displayCard() const {
    std::cout << "----------------------------------------\n";
    std::cout << "ID: " << id << " | Name: " << name << "\n";
    std::cout << "Dept: " << department << " | Sem: " << semester << "\n";
    std::cout << "Classes: " << attendedClasses << "/" << totalClasses << " (" 
              << std::fixed << std::setprecision(2) << calculateAttendancePercentage() << "%)\n";
    std::cout << "Consecutive Absences: " << consecutiveAbsences << "\n";
    std::cout << "Risk Score: " << riskScore << " | Category: " << riskCategory << "\n";
    std::cout << "----------------------------------------\n";
}
