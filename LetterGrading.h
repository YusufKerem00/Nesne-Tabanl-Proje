/*
 * Dosya   : LetterGrading.h
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: AA-FF harf notu sistemini uygulayan notlandirma politikasi.
 */
#ifndef LETTER_GRADING_H
#define LETTER_GRADING_H

#include "GradingPolicy.h"

#include <string>

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;

    LetterGrading* clone() const override;

    std::string getName() const override;
};

#endif // LETTER_GRADING_H
