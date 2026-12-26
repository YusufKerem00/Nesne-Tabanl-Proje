/*
 * Dosya   : GradingPolicy.cpp
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: GradingPolicy soyut sinifinin ortak yardimci metotlarinin
 *           gerceklestirimi.
 */
#include "GradingPolicy.h"
#include <cmath>
#include <limits>
#include <stdexcept>

GradingPolicy::~GradingPolicy() {}

double GradingPolicy::normalizeAverage(double average) {
    const double maxValue =  std::numeric_limits<double>::max();
    if(!(average == average && average >= -maxValue && average <= maxValue)) {
        throw std::invalid_argument("Ortalama gecerli bir sayi olmalidir.");
    }
    if(average < 0.0) {
        throw std::invalid_argument("Ortalama negatif olamaz.");
    }

    if(average > 100.0) {
        average = 100.0;
    }
    return std::floor(average * 100.0 + 0.5 + 1e-9) / 100.0;
}
