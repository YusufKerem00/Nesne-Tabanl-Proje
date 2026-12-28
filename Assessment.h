/*
 * Dosya   : Assessment.h
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Tum degerlendirme turleri icin soyut temel
 *           sinif.
 */
#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

class Assessment {
public:
    Assessment(const std::string& name, double weight);

    virtual ~Assessment();

    const std::string& getName() const;
   double getWeight() const;

   virtual double getMaxScore() const =0;

   void validateScore(double score) const;

   virtual double contribution(double score) const = 0;

   virtual bool isPassing(double score) const;

   virtual Assessment* clone() const =0;

   virtual std::string getType() const =0;

protected:
    Assessment(const Assessment&) = default;
    Assessment& operator=(const Assessment&) = default;

    static bool isFiniteNumber(double value);
private:
    std::string name;
    double weight;
};

#endif // ASSESSMENT_H
