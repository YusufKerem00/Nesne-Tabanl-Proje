/*
 * Dosya   : Exam.h
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Sinav degerlendirme sinifi. 100 uzerinden puanlanir ve
 *           istege bagli bir minimum gecme puani icerir.
 */
#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"
#include <string>

class Exam : public Assessment {
public:
    Exam(const std::string& name, double weight, double minScore = 0.0);
    double getMinScore() const;

    double getMaxScore() const override;

    double contribution(double score) const override;

    bool isPassing(double score) const override;

    Exam* clone() const override;

    std::string getType() const override;

private:
    double minScore;
};

#endif // EXAM_H
