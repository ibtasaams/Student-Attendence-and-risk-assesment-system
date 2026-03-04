#include "FaceRecognizer.h"
#include <iostream>
#include <vector>
#include <opencv2/imgproc.hpp>

FaceRecognizer::FaceRecognizer(const std::string& modelPath, const std::string& cascadePath) {
    modelLoaded = false;
    cascadeLoaded = false;
    try {
        model = torch::jit::load(modelPath);
        model.eval();
        modelLoaded = true;
    } catch (const c10::Error& e) {
        std::cerr << "Error loading PyTorch model: " << modelPath << "\n" << e.what() << "\n";
    }

    if (!faceCascade.load(cascadePath)) {
        std::cerr << "Error loading Haar Cascade: " << cascadePath << "\n";
    } else {
        cascadeLoaded = true;
    }
}

bool FaceRecognizer::isReady() const {
    return modelLoaded && cascadeLoaded;
}

std::vector<cv::Rect> FaceRecognizer::detectFaces(const cv::Mat& frame) {
    std::vector<cv::Rect> faces;
    if (!cascadeLoaded) return faces;

    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);

    faceCascade.detectMultiScale(
        gray, faces, 1.1, 4, 
        cv::CASCADE_SCALE_IMAGE, cv::Size(60, 60)
    );
    return faces;
}

cv::Mat FaceRecognizer::getLargestFaceCrop(const cv::Mat& frame, cv::Rect& outBox) {
    std::vector<cv::Rect> faces = detectFaces(frame);
    if (faces.empty()) {
        outBox = cv::Rect();
        return cv::Mat();
    }

    // Find the largest face
    size_t largestIdx = 0;
    double maxArea = 0;
    for (size_t i = 0; i < faces.size(); i++) {
        double area = faces[i].area();
        if (area > maxArea) {
            maxArea = area;
            largestIdx = i;
        }
    }

    outBox = faces[largestIdx];
    cv::Mat crop = frame(outBox).clone();
    cv::Mat resized;
    cv::resize(crop, resized, cv::Size(160, 160));
    return resized;
}

std::vector<float> FaceRecognizer::getEmbedding(const cv::Mat& faceCrop) {
    std::vector<float> defaultRet;
    if (!modelLoaded || faceCrop.empty()) return defaultRet;

    // Convert BGR to RGB
    cv::Mat rgb;
    cv::cvtColor(faceCrop, rgb, cv::COLOR_BGR2RGB);

    // Convert to Float and normalize (x - 127.5) / 128.0
    cv::Mat floatImg;
    rgb.convertTo(floatImg, CV_32FC3);
    floatImg = (floatImg - 127.5f) / 128.0f;

    // Create tensor from image: HWC to CHW
    auto tensor = torch::from_blob(floatImg.data, {1, 160, 160, 3}, torch::kFloat32);
    tensor = tensor.permute({0, 3, 1, 2}).contiguous();

    std::vector<torch::jit::IValue> inputs;
    inputs.push_back(tensor);

    try {
        // Forward pass
        torch::Tensor output = model.forward(inputs).toTensor();
        
        // Ensure it's 1-dimensional on CPU and floats
        output = output.squeeze().cpu().to(torch::kFloat32);

        // Copy tensor data to std::vector
        std::vector<float> embedding(output.data_ptr<float>(), output.data_ptr<float>() + output.numel());
        return embedding;
    } catch (const c10::Error& e) {
        std::cerr << "Runtime error during model inference:\n" << e.what() << "\n";
        return defaultRet;
    }
}
