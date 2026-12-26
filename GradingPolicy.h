/*
 * Dosya   : GradingPolicy.h
 * Yazar   : Salih Bilgiç
 * Tarih   : 26.12.2026
 * Aciklama: Notlandirma politikalari icin soyut temel sinif.
 *           Strategy ve Prototype tasarim desenlerini kullanir.
 */
#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

class GradingPolicy {
public:
    virtual ~GradingPolicy();

    virtual std::string letterFor(double average, bool passed) const =0;

    virtual GradingPolicy* clone() const =0;

    virtual std::string getName() const =0;
protected:
    GradingPolicy() = default;

    GradingPolicy(const GradingPolicy&) = default;
    GradingPolicy& operator=(const GradingPolicy&) = default;

    static double normalizeAverage(double average);
};

#endif // GRADING_POLICY_H
