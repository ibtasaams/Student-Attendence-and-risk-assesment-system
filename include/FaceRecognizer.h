#ifndef FACERECOGNIZER_H
#define FACERECOGNIZER_H

#include <string>
#include <vector>
#include <memory>
#include <opencv2/opencv.hpp>
#include <torch/script.h>

class FaceRecognizer {
private:
    torch::jit::script::Module model;
    cv::CascadeClassifier faceCascade;
    bool modelLoaded;
    bool cascadeLoaded;

public:
    FaceRecognizer(const std::string& modelPath = "models/facenet.pt", 
                   const std::string& cascadePath = "haarcascade_frontalface_default.xml");

    bool isReady() const;

    // Detect faces in an image and return bounding boxes
    std::vector<cv::Rect> detectFaces(const cv::Mat& frame);

    // Get embedding from a cropped face image (should be 160x160)
    std::vector<float> getEmbedding(const cv::Mat& faceCrop);

    // Helper: extract the largest face from an image and return its crop
    // Returns empty Mat if no face is found
    cv::Mat getLargestFaceCrop(const cv::Mat& frame, cv::Rect& outBox);
};

#endif // FACERECOGNIZER_H
