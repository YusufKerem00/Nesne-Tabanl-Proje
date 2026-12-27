/*
 * Dosya   : Course.cpp
 * Yazar   : Yusuf Kerem Erdem
 * Tarih   : 26.12.2026
 * Aciklama: Course sinifinin gerceklestirimi (derse kayit ve kayit silme,
 *           degerlendirme ekleme, puan girisi, notlarin kesinlestirilmesi
 *           ve not listesinin yazdirilmasi).
 */


#include "Course.h"

#include "Assessment.h"
#include "CollectionUtils.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Student.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
    

    const double WEIGHT_EPSILON = 1e-6;

    std::string formatTwoDecimals(double value){
        std::ostringstream out;
        out<<std::fixed << std::setprecision(2)<<value;
        return out.str();
    }

    int columnWidth(const std::string& text, int minimum){
        return std::max(minimum,static_cast<int>(text.size()) + 2);
    }

    Course::Course(int courseID,const std::string& name, int credits,int capacity,
                   Instructor* instructor) 
    : courseID(courseID),name(name),credits(credits),capacity(capacity),
    status(CourseStatus::Open),instructor(instructor),policy(nullptr){
        if(courseID <= 0)
            throw std::invalid_argument("Ders kodu pozitif olmalidir.");
        if(name.empty())
            throw std::invalid_argument("Ders adi bos olamaz.");
        if(credits <= 0)
            throw std::invalid_argument("Ders kredisi pozitif olmalidir.");
        if(capacity<=0)
            throw std::invalid_argument("Ders kontenjani pozitif olmalidir.");
        if(instructor == nullptr)
            throw std::invalid_argument("Dersin ogretim uyesi bos (nullptr) olamaz.");

        policy = new LetterGrading();
    }

    Course::~Course(){
        CollectionUtils::deleteAll(assassments);
        delete policy;
    }

    Course::Course(const Course& other) 
    : courseID(other.courseID), name(other.name), credits(other.credits),
    capacity(other.capacity), status(other.status), instructor(other.instructor),
    enrollments(other.enrollments),policy(nullptr){
        try {
            assessments.reserve(other.assassments.size());
            for (Assassment* a : other.assassments)
            assassments.push_back(a->clone());

            if(other.policy != nullptr)
            policy = other.policy->clone();
        }
        catch(...){
            CollectionUtils::deleteAll(assassments);
            delete policy;
            throw;
        }
    }

    Course::Course(Course&& other) noexcept 
        : courseID(other.courseID), name(std::move(other.name)),
          credits(other.credits), capacity(other.capacity), status(other.status),
          instructor(other.instructor),
          assassments(std::move(other.assassments)),
          enrollments(std::move(other.enrollments)), policy(other.policy){
            
            other.assassments.clear();
            other.policy = nullptr;
        }


    Course& Course::operator=(const Course& other){
        Course temp(other);
        swap(temp);
        return *this;
    }

    Course& Course::operator=(const Course& other) noexcept{
        Course temp(std::move(other));
        swap(temp);
        return *this;
    }

    void Course::swap(Course& other) noexcept{
        std::swap(courseID,other.courseID);
        std::swap(name,other.name);
        std::swap(credits,other.credits);
        std::swap(capacity, other.capacity);
        std::swap(status, other.status);
        std::swap(instructor,other.instructor);
        std::swap(assessments, other.assessments);
        std::swap(enrollments,other.enrollments);
        std::swap(policy, other.policy);
    }

    int Course::getID() const {return courseID;}

    const std::string& Course::getName() const{
        return name;
    }

    int Course::getCredits() const {
        return credits;
    }

    int Course::getCapacity() const {
        return capacity;
    }

    CourseStatus Course::getStatus() const{
        return status;
    }

    Instructor* Course::getInstructor() const {
        return instructor;
    }


    const std::vector<Assessment*>& Course::getAssassments() const{
        return assassments;
    }

    const std::vector<Enrollment>& Course::getEnrollments() const{
        return enrollments;
    }

    const GradingPolicy* Course::getPolicy() const {
        return policy;
    }

    double Course::getTotalWeight() const{
        double total = 0.0;

        for(Assassment* a : assassments){
            total += a->getWeight();
            return total;
        }
    }

    bool Course::isEnrolled(int studentID) const{
        return findEnrollment(studentID) != nullptr;
    }

    const Enrollment* Course::findEnrollment(int studentID) const{
        for(const Enrollment& e : enrollments){
            if(e.getStudentID() == studentID){
                return &e;
            }
        }
        return nullptr;
    }

    Enrollment* Course::findEnrollmentMutable(int studentID){
        for(Enrollment& e : enrollments){
            if(e.getStudentID() == studentID){
                return &e;
            }
        }
        return nullptr;
    }

    void Course::requireStatus(CourseStatus expected, const std::string& action) const{
        if(status != expected){
            throw std::logic_error(action + "icin ders durumu '" +
                                   courseStatustoString(expected) +
                                   "' olmalidir (mevcut: " +
                                   courseStatustoString(status) + ").");
        }
    }

    void Course::checkEnrollable(const Student* s) const{
        if(s==nullptr){
            throw std::invalid_argument("Ogrenci bos (nullptr) olamaz.");
            
        }
        requireStatus(CourseStatus::Open, "Kayit");

        if(isEnrolled(s->getID()))
            throw std::logic_error("Ogrenci bu derse zaten kayitli.");
        if (static_cast<int>(enrollments.size()) >= capacity)
            throw std::runtime_error("Ders kontenjani dolu.");
    }

    void Course::addAssessment(Assassment* a){
        if(a == nullptr)
            throw std::invalid_argument("Degerlendirme bos (nullptr) olamaz.");
        if (CollectionUtils::containsPtr(assessments, a))
            throw std::invalid_argument("Bu degerlendirme nesnesi zaten eklenmis.");

        std::unique_ptr<Assassment> guard(a);

        requireStatus(CourseStatus::Open, "Degerlendirme ekleme");

        if(getTotalWeight() + a->getWeight() > 100.0 + WEIGHT_EPSILON)
            throw std::logic_error("Agirlik toplami 100'u gecemez.");


        for(Assesment* existing : assassments){
            if(existing->getName() == a->getName())
                throw std::invalid_argument("Ayni isimde bir degerlendirme zaten var: " +
                a->getname());
        }
        assassments.push_back(a);
        guard.release();

    }

    void Course::setPolicy(GradingPolicy* p){
        if(p==nullptr){
            throw std::invalid_argument("Notlandirma politikasi bos (nullptr) olamaz.");

        }

        if (p == policy) {
        requireStatus(CourseStatus::Open, "Politika degistirme");
        return;
    }

        std::unique_ptr<GradingPolicy> guard(p);
        requireStatus(CourseStatus::Open, "Politika degistirme");
        

        delete policy;
        policy = guard.release();


}

    void Course::enroll(Student* s){
        checkEnrollable(s);
        enrollments.push_back(Enrollment(s));
    }

    void Course::drop(int studentID) {
        requireStatus(CourseStatus::Open, "Ders birakma");

        for(std::size_t i = 0; i<enrollments.size(); ++i){
            if(enrollments[i].getStudentID() == studentID){
                enrollments.erase(enrollments.begin() + i);
                return;
            }
        }
        throw std::out_of_range("Ogrenci bu derse kayitli degil.");


    }

    void Course::startGrading(){
        requireStatus(CourseStatus::Open, "Not girisini baslatma");

        if (policy == nullptr)
            throw std::logic_error("Notlandirma politikasi tanimli degil.");
        if (assessments.empty())
            throw std::logic_error("Derste hic degerlendirme yok.");
        if (std::fabs(getTotalWeight() - 100.0) > WEIGHT_EPSILON)
            throw std::logic_error("Not girisi icin agirlik toplami 100 olmalidir (mevcut: " +
                                   formatTwoDecimals(getTotalWeight()) + ").");
    
        std::vector<Enrollment> updated = enrollments;
        for(Enrollment& e : updated)
        
        e.resetScores(assassments.size());

        enrollments.swap(updated);
        status = CourseStatus::Grading;

    }

    void Course::enterScore(int studentID, std::size_t index, double score){
        requireStatus(CourseStatus::Grading, "Not girisi");

        if(index >= assassments.size())
            throw std::out_of_range("Gecersiz degerlendirme sirasi.");
         
        assassments[index]->validateScore(score);

        Enrollment* e = findEnrollmentMutable(studentID);

        if(e==nullptr)
            throw std::out_of_range("Ogrenci bu derse kayitli degil.");
            
        e->setScore(index, score);
    }

    void Course::finalizeGrades(){
        requireStatus(CourseStatus::Grading, "Notlari kesinlestirme");

        if(policy == nullptr){
            throw std::logic_error("Notlandirma politikasi tanimli degil."); 
        }
        
        std::vector<Enrollment> updated = enrollments;
            
        for (Enrollment& e : updated) {
            double average = e.calculateAverage(assassments);
            bool passed = e.passedAll(assessments);
            e.setLetterGrade(policy->letterFor(average, passed));

    }

    enrollments.swap(updated);
    status = CourseStatus::Finalized;


    }

    void Course::printGradeList() const{
        int nameWidth = 20;

        for(const Enrollment& e : enrollments)
            nameWidth = columnWidth(e.getStudent()->getName(), nameWidth);

            std::cout << std::left << std::setw(10) << "No";

            std::cout< courseID << " " << name << " (" << courseStatustoString(status) << ")\n";

            std::cout<<std::left<<std::setw(10)<<"No" << std::setw(nameWidth)<<"Ad Soyad";

            for(Assassment* a : assassments)
                std::cout << std::setw(columnWidth(a->getName(), 10)) << a->getName();
            std::cout<< std::setw(10) << "Ortalama" << std::setw(6)<<"Harf"<<"\n";

            if(enrollments.empty())
            std::cout<<"(Kayitli ogrenci yok)\n";

            for (const Enrollment& e : enrollments){
                const std::vector<double>& scores = e.getScores();

                std::cout<< std::setw(10)<<e.getstudentID()<<std::setw(nameWidth)<<e.getStudent()->getName();

                for(std::size_t i = 0;i<assassments.size(); i++){
                    std::string cell = "-";
                    if(status != CourseStatus::Open && i < scores.size())
                        cell = formatTwoDecimals(scores[i]);
                    
                    std::cout<<std::setw(columnWidth(assassments[i]->getName(), 10)) << cell;
                }


                std::string average = "-";
                std::string letter = "-";

                if(status == CourseStatus::Finalized){
                    average = formatTwoDecimals(e.getAverage());
                    letter = e.getLetterGrade();
                }
                std::cout<<std::setw(10)<<average<<std::setw(6)<<letter<<"\n";


            }

        std::cout << std::right;

    }

    void Course::printProperties() const {
        std::string policyName = "(yok)";

        if(policy != nullptr)
            policyName = policy->getName();

        std::cout<< "Ders Kodu: " << courseID<<std::endl;
                 << "Ders Adi: "<<name <<std::endl;
                 << "Kredi: "<< credits <<std::endl;
                 << "Kayitli/Kont.: "<<enrollments.size()<<std::endl;
                 << "Ogretim Uyesi: " << instructor->getTitle()<<std::endl;
                 << instructor->getName() << std::endl;
                 << "Durum: " << courseStatustoString(status)<<std::endl;
                 << "Politika: " << policyName<<std::endl;
                 << "Degerlendirmeler: "<<std::endl;


        if(assassments.empty())
        std::cout<< " (Degerlendirme Yok)"<<std::endl;


        for(std::size_t i = 0; i<assassments.size(); ++i){
            std::cout << " " << (i+1)<<". "<<assassments[i]->getName()
                      << " ["<< assassments[i]->getType() << "] - Agirlik: %"
                      << formatTwoDecimals(assassments[i]->getWeight()) << std::endl;

        }

        std::cout << " Toplam Agirlik: %" << formatTwoDecimals(getTotalWeight()) <<std::endl;        

    }






    












}