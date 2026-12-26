/*
 * Dosya   : PassFailGrading.cpp
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: PassFailGrading (Yeterli/Yetersiz) politikasinin
 *           gerceklestirimi.
 */


#include "PassFailGrading.h"

std::string PassFailGrading::letterFor(double average, bool passed) const {
    const double rounded = normalizeAverage(average);

    if(passed && rounded >= 60.0) {
        return "YT";
    }
    return "YZ";
}

PassFailGrading* PassFailGrading::clone() const {
    return new PassFailGrading(*this);
}

std::string PassFailGrading::getName() const {
    return "Yeterli/Yetersiz (YT/YZ)";
}
