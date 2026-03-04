#ifndef FACEENROLLMENT_H
#define FACEENROLLMENT_H

#include <string>
#include "FaceRecognizer.h"
#include "EmbeddingManager.h"

class FaceEnrollment {
private:
    FaceRecognizer& recognizer;
    const EmbeddingManager& embeddingManager;

public:
    FaceEnrollment(FaceRecognizer& rec, const EmbeddingManager& em);

    // Starts the webcam capture loop to enroll a student
    // Returns true if enrollment was successful, false if cancelled
    bool enrollStudent(const std::string& studentId);
};

#endif // FACEENROLLMENT_H
