/*
 * Dosya   : Homework.cpp
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Homework (Odev) sinifinin gerceklestirimi.
 */
#include "Homework.h"
#include <stdexcept>

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
     if(!isFiniteNumber(maxScore)) {
        throw std::invalid_argument("Maksimum puan gecerli bir sayi olmalidir.");
     }
     if(maxScore <= 0.0) {
        throw std::invalid_argument("Maksimum puan 0'dan buyuk olmalidir.");
     }  
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / maxScore;
}

Homework* Homework::clone() const {
    return new Homework(*this);
}
std::string Homework::getType() const {
    return "Homework";
}
