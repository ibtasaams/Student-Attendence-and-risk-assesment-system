#include "EmbeddingManager.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <sstream>

EmbeddingManager::EmbeddingManager(const std::string& dir) : embeddingsDir(dir) {}

bool EmbeddingManager::saveEmbedding(const std::string& studentId, const std::vector<float>& embedding) const {
    if (embedding.empty()) return false;

    std::string filepath = embeddingsDir + studentId + ".emb";
    std::ofstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filepath << " for writing embeddings.\n";
        return false;
    }

    for (size_t i = 0; i < embedding.size(); ++i) {
        file << embedding[i];
        if (i < embedding.size() - 1) {
            file << " ";
        }
    }
    file.close();
    return true;
}

bool EmbeddingManager::loadEmbedding(const std::string& studentId, std::vector<float>& embedding) const {
    std::string filepath = embeddingsDir + studentId + ".emb";
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        return false;
    }

    embedding.clear();
    std::string line;
    if (std::getline(file, line)) {
        std::istringstream iss(line);
        float val;
        while (iss >> val) {
            embedding.push_back(val);
        }
    }
    file.close();
    return !embedding.empty();
}

bool EmbeddingManager::embeddingExists(const std::string& studentId) const {
    std::string filepath = embeddingsDir + studentId + ".emb";
    std::ifstream file(filepath);
    return file.good();
}

double EmbeddingManager::calculateCosineSimilarity(const std::vector<float>& a, const std::vector<float>& b) {
    if (a.size() != b.size() || a.empty() || b.empty()) {
        // Different sizes or empty vectors cannot be compared
        return 0.0;
    }

    double dotProduct = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (size_t i = 0; i < a.size(); ++i) {
        dotProduct += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0.0 || normB == 0.0) {
        return 0.0;
    }

    return dotProduct / (std::sqrt(normA) * std::sqrt(normB));
}
