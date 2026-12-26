/*
 * Dosya   : Homework.h
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Odev degerlendirme sinifi. Maksimum puani ayarlanabilir
 *           (ornegin 10 veya 100 uzerinden).
 */
#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"
#include <string>

class Homework : public Assessment {
public:
    Homework(const std::string& name, double weight, double maxScore = 100.0);

    double getMaxScore() const override;

    double contribution(double score) const override;

    Homework* clone() const override;

    std::string getType() const override;
private:
    double maxScore;
};

#endif // HOMEWORK_H
