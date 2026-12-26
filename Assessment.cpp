/*
 * Dosya   : Assessment.cpp
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Assessment soyut temel sinifinin ortak metotlarinin
 *           gerceklestirimi (kurucu, dogrulama, varsayilan gecme kurali).
 */
#include "Assessment.h"
#include <limits>
#include <stdexcept>

Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    if(name.empty()) {
        throw std::invalid_argument("Degerlendirme adi bos olamaz.");
    }
    if(!isFiniteNumber(weight)) {
        throw std::invalid_argument("Agirlik gecerli bir sayi olmali.");
    }
    if(!(weight > 0.0 && weight <= 100.0)) {
        throw std::invalid_argument("Agirlik 0'dan buyuk ve en fazla 100 olmalidir.");

    }
}

Assessment::~Assessment() {}

const std::string& Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

bool Assessment::isFiniteNumber(double value) {
    const double maxValue = std::numeric_limits<double>::max();
    return value == value && value >= -maxValue && value <= maxValue;
}

void Assessment::validateScore(double score) const {
    if(!isFiniteNumber(score)) {
        throw std::invalid_argument("Puan gecerli bir sayi olmalidir.");
    }
    if(score < 0.0 || score > getMaxScore()) {
        throw std::out_of_range("Puan izin verilen aralik disinda");
    }
}

bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}

