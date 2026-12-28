/*
 * Dosya   : Project.h
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Proje degerlendirme sinifi. 100 uzerinden puanlanir ancak
 *           bonusLimit kadar ek (bonus) puana izin verir.
 */
#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"
#include <string>

class Project : public Assessment {
public:
    Project(const std::string& name, double weight, double bonusLimit = 0.0);

    double getBonusLimit() const;

    double getMaxScore() const override;

    double contribution(double score) const override;

    Project* clone() const override;

    std::string getType() const override;
private:
    double bonusLimit;
};

#endif // PROJECT_H
