#include "FaceEnrollment.h"
#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

FaceEnrollment::FaceEnrollment(FaceRecognizer& rec, const EmbeddingManager& em) 
    : recognizer(rec), embeddingManager(em) {}

bool FaceEnrollment::enrollStudent(const std::string& studentId) {
    if (!recognizer.isReady()) {
        std::cerr << "Face Recognizer is not ready. Make sure models are loaded.\n";
        return false;
    }

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Error: Could not open webcam.\n";
        return false;
    }

    std::cout << "Starting Enrollment for Student ID: " << studentId << "\n";
    std::cout << "Please look at the camera. Press 'e' when ready to enroll. Press 'q' to cancel.\n";

    cv::Mat frame;
    bool success = false;
    
    while (true) {
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "Error: Empty frame from webcam.\n";
            break;
        }

        // Clone to draw UI
        cv::Mat displayFrame = frame.clone();
        cv::Rect faceBox;
        cv::Mat faceCrop = recognizer.getLargestFaceCrop(frame, faceBox);

        if (!faceBox.empty()) {
            // Draw box around face
            cv::rectangle(displayFrame, faceBox, cv::Scalar(0, 255, 0), 2);
            cv::putText(displayFrame, "Face Detected - Press 'e' to capture", 
                        cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.7, 
                        cv::Scalar(0, 255, 0), 2);
        } else {
            cv::putText(displayFrame, "No face detected", 
                        cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.7, 
                        cv::Scalar(0, 0, 255), 2);
        }

        cv::imshow("Face Enrollment", displayFrame);

        char key = (char)cv::waitKey(30);
        if (key == 'q' || key == 27) { // 27 is ESC
            std::cout << "Enrollment cancelled.\n";
            break;
        } else if (key == 'e' || key == 'E') {
            if (faceBox.empty()) {
                std::cout << "Cannot enroll: No face detected. Please try again.\n";
            } else {
                std::cout << "Extracting features...\n";
                // We will quickly grab the embedding
                std::vector<float> embedding = recognizer.getEmbedding(faceCrop);
                if (embedding.empty()) {
                    std::cerr << "Failed to extract embedding.\n";
                } else {
                    if (embeddingManager.saveEmbedding(studentId, embedding)) {
                        std::cout << "Enrollment successful!\n";
                        success = true;
                        break;
                    } else {
                        std::cerr << "Failed to save embedding to file.\n";
                    }
                }
            }
        }
    }

    cap.release();
    cv::destroyAllWindows();
    return success;
}
