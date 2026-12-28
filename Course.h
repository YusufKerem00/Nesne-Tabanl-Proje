/*
 * Dosya   : Course.h
 * Yazar   : Yusuf Kerem Erdem
 * Tarih   : 26.12.2026
 * Aciklama: Course sinifinin bildirimi. Dersin bilgilerini, durumunu,
 *           ogretim uyesini, degerlendirmelerini, ogrenci kayitlarini
 *           ve notlandirma politikasini tutar.
 */


#ifndef COURSE_H
#define COURSE_H


#include "CourseStatus.h"
#include "Enrollment.h"


#include <cstddef>
#include <string>
#include <vector>


class Assessment;
class GradingPolicy;
class Student;
class Instructor;


class Course{

    private:

    void requireStatus(CourseStatus expected, const std::string& action) const;

    Enrollment* findEnrollmentMutable(int studentID);


    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    std::vector<Assessment*> assessments;
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;


    public:


    Course(int courseID,const std::string &name,int credits,int capacity, Instructor* instructor);


    ~Course();
    Course (const Course& other);
    Course(Course&& other ) noexcept;
    Course& operator=(const Course& other);
    Course& operator=(Course&& other) noexcept;
    void swap(Course& other) noexcept;


    int getID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    
    const GradingPolicy* getPolicy() const;

    double getTotalWeight() const;

    bool isEnrolled(int studentID) const;

    const Enrollment* findEnrollment(int studentID) const;


    void checkEnrollable(const Student* s) const;

    void addAssessment(Assessment* a);

    void setPolicy(GradingPolicy* p);

    void enroll(Student* s);

    void drop(int studentID);

    void startGrading();

    void enterScore(int studentID,std::size_t index,double score);

    void finalizeGrades();
    
    void printGradeList() const;

    void printProperties() const;

    

};



#endif
