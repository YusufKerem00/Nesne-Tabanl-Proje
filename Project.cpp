/*
 * Dosya   : Project.cpp
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Project (Proje) sinifinin gerceklestirimi.
 */

#include "Project.h"
#include <stdexcept>

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name,weight), bonusLimit(bonusLimit) {
        if(!isFiniteNumber(bonusLimit)) {
            throw std::invalid_argument("Bonus limiti gecerli bir sayi olmalidir.");
        }
        if(bonusLimit < 0.0) {
            throw std::invalid_argument("Bonus limiti negatif olamaz");
        }
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100;
}

Project* Project::clone() const {
    return new Project(*this);
}

std::string Project::getType() const {
    return "Project";
}
