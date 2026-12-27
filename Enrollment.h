/*
 * Dosya   : Enrollment.h
 * Yazar   : Yusuf Kerem Erdem
 * Tarih   : 26.12.2026
 * Aciklama: Enrollment sinifinin bildirimi. Bir ogrencinin bir dersteki
 *           kaydini; puanlarini, ortalamasini ve harf notunu tutar.
 */


#ifndef ENROLLMENT_H
#define ENROLLMENT_H


#include <cstddef>
#include <string>
#include <vector>


class Student;
class Assassment;


class Enrollment{

    private:

    double scoreAt(std::size_t index) const;

    Student* student;
    std::vector<double> scores;
    double average;
    std::string letterGrade;

    public:

    explicit Enrollment(Student* student);

    Student* getStudent() const;

    int getStudentID() const;

    void resetScores(std::size_t count);

    void setScore(std::size_t index, double score);

    const std::vector<double>& getScores() const;

    double calculateAverage(const std::vector<Assassment*>& assassments);

    bool passedAll(const std::vector<Assassment*>& assassments) const;

    void setLetterGrade(const std::string& g);

    double getAverage() const;

    const std::string& getLetterGrade() const;



};


#endif