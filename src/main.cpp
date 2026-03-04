#include "AttendanceManager.h"
#include "FaceRecognizer.h"
#include "FaceEnrollment.h"
#include "EmbeddingManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>
#include <opencv2/highgui.hpp>

void displayMenu() {
    std::cout << "\n============================================\n";
    std::cout << " Smart AI-Powered Student Attendance System\n";
    std::cout << "============================================\n";
    std::cout << "1. Enroll Student (Face Recognition)\n";
    std::cout << "2. Start Face Attendance\n";
    std::cout << "3. Add New Student (Manual)\n";
    std::cout << "4. Update Student Info\n";
    std::cout << "5. Search Student\n";
    std::cout << "6. Mark Daily Attendance For All (Manual)\n";
    std::cout << "7. Mark Individual Attendance (Manual)\n";
    std::cout << "8. View Full Reports\n";
    std::cout << "9. View High-Risk Students\n";
    std::cout << "10. View Dashboard Summary\n";
    std::cout << "11. Admin: Configure Risk Weights\n";
    std::cout << "0. Exit\n";
    std::cout << "============================================\n";
    std::cout << "Enter your choice: ";
}

std::string getPassword() {
    std::string pass;
    std::cout << "Enter Admin Password: ";
    std::cin >> pass;
    return pass;
}

int main() {
    try {
        AttendanceManager manager;
        EmbeddingManager embManager("data/embeddings/");
        FaceRecognizer recognizer("models/facenet.pt", "haarcascade_frontalface_default.xml");
        FaceEnrollment enrollment(recognizer, embManager);

        const std::string ADMIN_PASS = "admin123";
        
        // Initial Admin Login
        bool loggedIn = false;
        while (!loggedIn) {
            std::cout << "System Locked.\n";
            if (getPassword() == ADMIN_PASS) {
                loggedIn = true;
                std::cout << "Login Successful!\n";
            } else {
                std::cout << "Incorrect Password! Try again.\n";
            }
        }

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
                    case 1: { // Enroll Face
                        std::cout << "Enter Student ID to Enroll: "; std::cin >> id;
                        if (!manager.getStudentById(id)) {
                            std::cout << "Student ID not found in database. Add student first.\n";
                        } else {
                            enrollment.enrollStudent(id);
                        }
                        break;
                    }
                    case 2: { // Start Face Attendance
                        if (!recognizer.isReady()) {
                            std::cout << "Face Recognizer not initialized. Missing models?\n";
                            break;
                        }

                        // Load all embeddings into memory for fast comparison
                        std::cout << "Loading Student Embeddings...\n";
                        std::vector<std::pair<std::string, std::vector<float>>> knownFaces;
                        for (const auto& s : manager.getStudents()) {
                            std::vector<float> emb;
                            if (embManager.loadEmbedding(s.getId(), emb) && !emb.empty()) {
                                knownFaces.push_back({s.getId(), emb});
                            }
                        }
                        
                        if (knownFaces.empty()) {
                            std::cout << "No faces enrolled yet! Please enroll students first (Option 1).\n";
                            break;
                        }

                        std::cout << "Loaded " << knownFaces.size() << " face encodings.\n";
                        std::cout << "Opening Webcam... Press 'q' to stop Face Attendance.\n";
                        
                        cv::VideoCapture cap(0);
                        if (!cap.isOpened()) {
                            std::cout << "Error: Could not open webcam.\n";
                            break;
                        }

                        cv::Mat frame;
                        // Avoid spamming attendance logs multiple times a second
                        std::string lastMarkedId = "";
                        int framesSinceLastMark = 0;

                        while (true) {
                            cap >> frame;
                            if (frame.empty()) break;

                            cv::Mat displayFrame = frame.clone();
                            cv::Rect faceBox;
                            cv::Mat faceCrop = recognizer.getLargestFaceCrop(frame, faceBox);

                            if (!faceBox.empty() && !faceCrop.empty()) {
                                std::vector<float> emb = recognizer.getEmbedding(faceCrop);
                                std::string bestMatchId = "Unknown Person";
                                double bestSim = 0.0;
                                const double THRESHOLD = 0.70;

                                if (!emb.empty()) {
                                    for (const auto& kv : knownFaces) {
                                        double sim = EmbeddingManager::calculateCosineSimilarity(emb, kv.second);
                                        if (sim > bestSim) {
                                            bestSim = sim;
                                            bestMatchId = kv.first;
                                        }
                                    }
                                }

                                if (bestSim >= THRESHOLD) {
                                    Student* s = manager.getStudentById(bestMatchId);
                                    if (s) {
                                        // Draw Box Green for matched
                                        cv::rectangle(displayFrame, faceBox, cv::Scalar(0, 255, 0), 2);
                                        std::string label = s->getName() + " (" + std::to_string(int(bestSim*100)) + "%)";
                                        cv::putText(displayFrame, label, 
                                                    cv::Point(faceBox.x, faceBox.y - 10), 
                                                    cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 255, 0), 2);
                                        
                                        // Auto-mark attendance
                                        framesSinceLastMark++;
                                        if (bestMatchId != lastMarkedId || framesSinceLastMark > 30) {
                                            manager.markAttendance(bestMatchId, true);
                                            lastMarkedId = bestMatchId;
                                            framesSinceLastMark = 0;
                                        }
                                    }
                                } else {
                                    cv::rectangle(displayFrame, faceBox, cv::Scalar(0, 0, 255), 2);
                                    cv::putText(displayFrame, "Unknown Person", 
                                                cv::Point(faceBox.x, faceBox.y - 10), 
                                                cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 255), 2);
                                }
                            }

                            cv::imshow("Face Attendance View", displayFrame);

                            char key = (char)cv::waitKey(30);
                            if (key == 'q' || key == 27) {
                                break;
                            }
                        }
                        cap.release();
                        cv::destroyAllWindows();
                        break;
                    }
                    case 3: // Add Student
                        std::cout << "Enter ID: "; std::cin >> id;
                        std::cout << "Enter Name (no spaces): "; std::cin >> name;
                        std::cout << "Enter Dept: "; std::cin >> dept;
                        std::cout << "Enter Semester: "; std::cin >> sem;
                        manager.addStudent(id, name, dept, sem);
                        break;
                    case 4: // Update Student
                        std::cout << "Enter ID to update: "; std::cin >> id;
                        std::cout << "Enter New Name: "; std::cin >> name;
                        std::cout << "Enter New Dept: "; std::cin >> dept;
                        std::cout << "Enter New Semester: "; std::cin >> sem;
                        manager.updateStudent(id, name, dept, sem);
                        break;
                    case 5: // Search Student
                        std::cout << "Enter ID to search: "; std::cin >> id;
                        manager.searchStudent(id);
                        break;
                    case 6: // Mark All
                        manager.markDailyAttendanceForAll();
                        break;
                    case 7: // Mark Individual
                        std::cout << "Enter ID: "; std::cin >> id;
                        std::cout << "Present? (y/n): "; std::cin >> p;
                        present = (p == 'y' || p == 'Y');
                        manager.markAttendance(id, present);
                        break;
                    case 8: // Report
                        manager.generateAttendanceReport();
                        manager.displayDashboard();
                        break;
                    case 9: // High Risk
                        manager.generateHighRiskReport();
                        break;
                    case 10: // Dashboard
                        manager.displayDashboard();
                        break;
                    case 11: // Admin configure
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
