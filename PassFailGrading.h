/*
 * Dosya   : PassFailGrading.h
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Yeterli/Yetersiz (YT/YZ) sistemini uygulayan notlandirma
 *           politikasi.
 */
#ifndef PASS_FAIL_GRADING_H
#define PASS_FAIL_GRADING_H

#include "GradingPolicy.h"
#include <string>

class PassFailGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;

    PassFailGrading* clone() const override;

    std::string getName() const override;
};

#endif // PASS_FAIL_GRADING_H
