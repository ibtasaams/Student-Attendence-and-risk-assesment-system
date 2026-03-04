#ifndef EMBEDDINGMANAGER_H
#define EMBEDDINGMANAGER_H

#include <string>
#include <vector>

class EmbeddingManager {
private:
    std::string embeddingsDir;

public:
    EmbeddingManager(const std::string& dir = "data/embeddings/");
    
    // Save a 128-d float embedding vector to a file
    bool saveEmbedding(const std::string& studentId, const std::vector<float>& embedding) const;
    
    // Load a 128-d float embedding vector from a file
    bool loadEmbedding(const std::string& studentId, std::vector<float>& embedding) const;
    
    // Check if an embedding file exists for a student
    bool embeddingExists(const std::string& studentId) const;

    // Calculate cosine similarity between two embedding vectors
    static double calculateCosineSimilarity(const std::vector<float>& a, const std::vector<float>& b);
};

#endif // EMBEDDINGMANAGER_H
