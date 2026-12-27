/*
 * Dosya   : Enrollment.cpp
 * Yazar   : Yusuf Kerem Erdem
 * Tarih   : 26.12.2026
 * Aciklama: Enrollment sinifinin gerceklestirimi (puan yonetimi, ortalama
 *           hesabi ve gecme kontrolu).
 */


#include "Enrollment.h"

#include "Assessment.h"
#include "CollectionUtils.h"
#include "Student.h"

#include <stdexcept>


Enrollment::Enrollment(Student* student) 
: student(student),scores(),average(0.0), letterGrade(""){
    if(student == nullptr){
        throw std::invalid_argument("Kayit icin ogrenci bos (nullptr) olamaz.");

    }

}

Student* Enrollment::getStudent() const{
    return student;
}

int Enrollment::getStudentID() const{
    return student->getId();
}

void Enrollment::resetScores(std::size_t count){
    scores.assign(count,0.0);
}

void Enrollment::setScore(std::size_t index,double score){
    if(index >= scores.size()){
        throw std::out_of_range("Gecersiz degerlendirme sirasi.");
    }
    scores[index] = score;
}

const std::vector<double>& Enrollment::getScores() const{
    return scores;
}

double Enrollment::scoreAt(std::size_t index) const{
    return(index < scores.size()) ? scores[index] : 0.0;
}

double Enrollment::calculateAverage(const std::vector<Assassment*>& assassments){
    double total = 0.0;

    for(std::size_t i = 0;i<assassments.size(); ++i){
        if(assassments[i] == nullptr){
            throw std::invalid_argument("Degerlendirme bos (nullptr) olamaz.");

        }
        total += assassments[i]->contribution(scoreAt(i));
    }

    if(total>100.0){
        total = 100.0
    }

    average = CollectionUtils::roundToTwoDecimals(total);
    return average;
}

bool Enrollment::passedAll(const std::vector<Assessment*>& assessments) const{
    for(std::size_t i = 0;i<assassments.size(); ++i){
        if(assassments[i] == nullptr){
            throw std::invalid_argument("Degerlendirme bos (nullptr) olamaz.");

        }
        if(!assassments[i]->isPassing(scoreAt(i))){
            return false;
        }
    }
    return true;
}

void Enrollment::getAverage() const{
    return average;
}

const std::string& Enrollment::getLetterGrade() const{
    return letterGrade;
}


