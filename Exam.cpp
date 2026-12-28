/*
 * Dosya   : Exam.cpp
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Exam (Sinav) sinifinin gerceklestirimi.
 */
#include "Exam.h"

#include <stdexcept>

Exam::Exam(const std::string& name,double weight, double minScore)
    : Assessment(name,weight), minScore(minScore) {
        if(!isFiniteNumber(minScore)) {
            throw std::invalid_argument("Minimum puan gecerli bir sayi olmalidir.");
        }
        if(minScore < 0.0 || minScore > 100.0) {
            throw std::invalid_argument("Minimum puan 0 ile 100 arasinda olmalidir.");
        }
    }

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100.0;
}

double Exam::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}

bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}

Exam* Exam::clone() const {
    return new Exam(*this);
}

std::string Exam::getType() const {
    return "Exam";
}
