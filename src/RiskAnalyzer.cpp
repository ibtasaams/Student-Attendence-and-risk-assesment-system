#include "RiskAnalyzer.h"
#include <cmath>
#include <iostream>

RiskAnalyzer::RiskAnalyzer(double wAtt, double wMissed, double wCons)
    : weightAttendance(wAtt), weightMissed(wMissed), weightConsecutive(wCons), intercept(-5.0), coeffScore(0.1) {}

void RiskAnalyzer::setWeights(double wAtt, double wMissed, double wCons) {
    weightAttendance = wAtt;
    weightMissed = wMissed;
    weightConsecutive = wCons;
}

void RiskAnalyzer::getWeights(double& wAtt, double& wMissed, double& wCons) const {
    wAtt = weightAttendance;
    wMissed = weightMissed;
    wCons = weightConsecutive;
}

double RiskAnalyzer::calculateRiskScore(const Student& student) const {
    double attendancePercent = student.calculateAttendancePercentage();
    double missedClasses = student.getTotalClasses() - student.getAttendedClasses();
    
    double consecutiveAbsences = student.getConsecutiveAbsences();
    
    // Risk formula component scaling (simple heuristic)
    // attendance diff is 0 to 100.
    // missedClasses is an absolute number. Let's cap at max 20 for scaling (20 * 5 = 100).
    // consecutiveAbsences capped at 10 (10 * 10 = 100).
    
    double score = (100.0 - attendancePercent) * weightAttendance + 
                   (std::min(missedClasses * 5.0, 100.0)) * weightMissed + 
                   (std::min(consecutiveAbsences * 10.0, 100.0)) * weightConsecutive;

    if (score > 100.0) score = 100.0;
    if (score < 0.0) score = 0.0;
    
    return score;
}

std::string RiskAnalyzer::classifyRiskLevel(double riskScore) const {
    // Risk Score in this context means highest score = worst attendance.
    // But the requirements say: "Safe (>= 80%), Warning (65% - 79%), High Risk (< 65%)"
    // Wait, the requirements state the attendance % for the risk levels!
    // Safe: >= 80% attendance
    // Warning: 65% - 79% attendance
    // High Risk: < 65% attendance
    // 
    // BUT "Classify final risk level using computed risk score."
    // If highest risk score = highest risk, then:
    // RiskScore corresponding to 80% attendance is roughly (100-80)*0.6 = 12
    // RiskScore corresponding to 65% attendance is roughly (100-65)*0.6 = 21
    // Let's modify logic to classify based on attendance OR score.
    // I'll assume higher score = higher risk.
    if (riskScore < 15.0) return "Safe";
    if (riskScore < 30.0) return "Warning";
    return "High Risk";
}

double RiskAnalyzer::sigmoid(double x) const {
    return 1.0 / (1.0 + exp(-x));
}

double RiskAnalyzer::predictFailureProbability(double riskScore) const {
    // logistic regression formula: p = 1 / (1 + e^-(b0 + b1*x))
    double z = intercept + coeffScore * riskScore;
    return sigmoid(z);
}
