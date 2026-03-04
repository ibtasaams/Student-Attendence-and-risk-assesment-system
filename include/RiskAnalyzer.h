#ifndef RISKANALYZER_H
#define RISKANALYZER_H

#include "Student.h"

class RiskAnalyzer {
private:
    double weightAttendance;
    double weightMissed;
    double weightConsecutive;

    // Optional logistic regression parameters (simplified)
    double intercept;
    double coeffScore;

    double sigmoid(double x) const;

public:
    RiskAnalyzer(double wAtt = 0.6, double wMissed = 0.2, double wCons = 0.2);

    void setWeights(double wAtt, double wMissed, double wCons);
    void getWeights(double& wAtt, double& wMissed, double& wCons) const;

    double calculateRiskScore(const Student& student) const;
    std::string classifyRiskLevel(double riskScore) const;
    
    // Optional logistic regression method to predict fail probability based on score
    double predictFailureProbability(double riskScore) const;
};

#endif // RISKANALYZER_H
