#include "AttendanceManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>

void displayMenu() {
    std::cout << "\n============================================\n";
    std::cout << " Smart AI-Powered Student Attendance System\n";
    std::cout << "============================================\n";
    std::cout << "1. Add New Student\n";
    std::cout << "2. Update Student Info\n";
    std::cout << "3. Search Student\n";
    std::cout << "4. Mark Daily Attendance For All\n";
    std::cout << "5. Mark Individual Attendance\n";
    std::cout << "6. Generate Full Attendance Report\n";
    std::cout << "7. Generate High-Risk Students Report\n";
    std::cout << "8. Sort Students by Risk Score\n";
    std::cout << "9. View Dashboard Summary\n";
    std::cout << "10. Admin: Configure Risk Weights\n";
    std::cout << "0. Exit\n";
    std::cout << "============================================\n";
    std::cout << "Enter your choice: ";
}

std::string getPassword() {
    // Basic password prompt for demonstration
    // In a real application, you'd disable terminal echo
    std::string pass;
    std::cout << "Enter Admin Password: ";
    std::cin >> pass;
    return pass;
}

int main() {
    try {
        AttendanceManager manager;
        const std::string ADMIN_PASS = "admin123";

        while (true) {
            displayMenu();
            int choice;
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Please enter a number.\n";
                continue;
            }

            if (choice == 0) {
                std::cout << "Exiting System... Data saved.\n";
                break;
            }

            std::string id, name, dept;
            int sem;
            bool present;
            char p;

            try {
                switch (choice) {
                    case 1:
                        std::cout << "Enter ID: "; std::cin >> id;
                        std::cout << "Enter Name (no spaces): "; std::cin >> name;
                        std::cout << "Enter Dept: "; std::cin >> dept;
                        std::cout << "Enter Semester: "; std::cin >> sem;
                        manager.addStudent(id, name, dept, sem);
                        break;
                    case 2:
                        std::cout << "Enter ID to update: "; std::cin >> id;
                        std::cout << "Enter New Name: "; std::cin >> name;
                        std::cout << "Enter New Dept: "; std::cin >> dept;
                        std::cout << "Enter New Semester: "; std::cin >> sem;
                        manager.updateStudent(id, name, dept, sem);
                        break;
                    case 3:
                        std::cout << "Enter ID to search: "; std::cin >> id;
                        manager.searchStudent(id);
                        break;
                    case 4:
                        manager.markDailyAttendanceForAll();
                        break;
                    case 5:
                        std::cout << "Enter ID: "; std::cin >> id;
                        std::cout << "Present? (y/n): "; std::cin >> p;
                        present = (p == 'y' || p == 'Y');
                        manager.markAttendance(id, present);
                        break;
                    case 6:
                        manager.generateAttendanceReport();
                        break;
                    case 7:
                        manager.generateHighRiskReport();
                        break;
                    case 8:
                        manager.sortStudentsByRiskScore();
                        break;
                    case 9:
                        manager.displayDashboard();
                        break;
                    case 10:
                        if (getPassword() == ADMIN_PASS) {
                            double wa, wm, wc;
                            std::cout << "Enter Attendance Weight (e.g. 0.6): "; std::cin >> wa;
                            std::cout << "Enter Missed Classes Weight (e.g. 0.2): "; std::cin >> wm;
                            std::cout << "Enter Consecutive Absences Weight (e.g. 0.2): "; std::cin >> wc;
                            manager.configureRiskWeights(wa, wm, wc);
                        } else {
                            std::cout << "Incorrect Password!\n";
                        }
                        break;
                    default:
                        std::cout << "Invalid choice.\n";
                }
            } catch (const std::exception& e) {
                std::cerr << "An error occurred during operation: " << e.what() << "\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Critical Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
