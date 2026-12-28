/*
 * Dosya   : LetterGrading.cpp
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: LetterGrading (Harf Notu) politikasinin gerceklestirimi.
 */
#include "LetterGrading.h"

std::string LetterGrading::letterFor(double average, bool passed) const {
    const double rounded = normalizeAverage(average);

    if(!passed) {
        return "FF";
    }

    if (rounded >= 90.0) return "AA";
    if (rounded >= 85.0) return "BA";
    if (rounded >= 80.0) return "BB";
    if (rounded >= 75.0) return "CB";
    if (rounded >= 70.0) return "CC";
    if (rounded >= 65.0) return "DC";
    if (rounded >= 60.0) return "DD";
    if (rounded >= 50.0) return "FD";
    return "FF";
}

LetterGrading* LetterGrading::clone() const {
    return new LetterGrading(*this);
}

std::string LetterGrading::getName() const {
    return "Harf Notu (AA-FF)";
}
