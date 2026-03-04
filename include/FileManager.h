#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Student.h"
#include <vector>
#include <map>
#include <string>

class FileManager {
private:
    std::string studentsFilePath;
    std::string configFilePath;

public:
    FileManager(std::string studentsFile = "data/students.csv", std::string configFile = "data/config.txt");

    // File Operations
    bool saveStudents(const std::vector<Student>& students);
    std::vector<Student> loadStudents();

    bool saveConfig(double attendanceWeight, double missedWeight, double consecutiveWeight);
    bool loadConfig(double& attendanceWeight, double& missedWeight, double& consecutiveWeight);
    
    // Ensure directories exist
    void initializeDirectories();
};

#endif // FILEMANAGER_H
