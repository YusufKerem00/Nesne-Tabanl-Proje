// Dosya: Department.cpp
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Department sinifinin kullanici, ders, kayit ve listeleme islemlerinin gerceklemesi.

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Assessment.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

Department::Department(string name){
    this->name = name;
}

Department::~Department(){
    for(size_t i = 0; i < courses.size();i++){
        delete courses[i];
    }
    courses.clear();
    
    for(size_t i = 0;i < users.size();i++){
        delete users[i];
    }
    users.clear();
}

string Department::getName() const{
    return this->name;
}

void Department::addUser(User* u){
    if(u == nullptr) throw runtime_error("Gecersiz kullanici!");

    if(findByID(users,u->getID()) != nullptr) throw runtime_error("Bu ID ile kayitli bir kullanici zaten var");

    users.push_back(u);
}

void Department::addCourse(Course* c){
    if(c == nullptr) throw runtime_error("Gecersiz ders!");

    if(findByID(courses,c->getID()) != nullptr) throw runtime_error("Bu ID ile kayitli bir ders zaten var");

    courses.push_back(c);
}

User* Department::login(string user,string pass) const{
    for(size_t i = 0; i < users.size(); i++){
        if(users[i]->checkAccount(user,pass)) return users[i];
    }
    throw runtime_error("Gecersiz kullanici adi veya sifre!");
}

Course* Department::findCourse(int courseID) const{
    Course* c = findByID(courses,courseID);
    
    if(c == nullptr) throw runtime_error("Ders bulunamadi!");

    return c;
}

void Department::enroll(Student* s,int courseID) {
    if(s == nullptr) throw runtime_error("Gecersiz ogrenci!");

    Course* c = findCourse(courseID);

    if (c->isEnrolled(s->getID())) throw runtime_error("Bu derse zaten kayitlisiniz!");

    int currentCredits = totalCredits(s->getID());
    if(currentCredits + c->getCredits() > s->getMaxCredits()) throw runtime_error("Kredi limiti asildi!");

    c->enroll(s);
}

int Department::totalCredits(int studentID) const{
    int total = 0;
    for(size_t i = 0;i < courses.size();i++){
        if(courses[i]->isEnrolled(studentID)) total += courses[i]->getCredits();
    }
    return total;
}

void Department::dropCourse(int studentID,int courseID){
    Course* c = findCourse(courseID);
    c->drop(studentID);
}

void Department::listCourses() const{
    if(courses.empty()){
        cout << "Kayitli ders yok." << endl;
        return;
    }

    for(size_t i = 0; i < courses.size(); i++){
        courses[i]->printProperties();
    }
}

void Department::showStudentCourses(Student* s) const{
    if(s == nullptr) throw runtime_error("Gecersiz ogrenci");

    bool found = false;
    for (size_t i = 0; i < courses.size(); i++) {
        Course* c = courses[i];
        if (c->isEnrolled(s->getID())) {
            found = true;
            const Enrollment* e = c->findEnrollment(s->getID());
            const vector<Assessment*>& assessments = c->getAssessments();
            const vector<double>& scores = e->getScores();

            cout << "\n" << c->getID() << " " << c->getName() << " | Kredi: " << c->getCredits() << " | Durum: " << courseStatustoString(c->getStatus()) << endl;

            cout << fixed << setprecision(2);
            if (c->getStatus() != CourseStatus::Open) {
                for (size_t j = 0; j < assessments.size(); j++) {
                    double sc = (j < scores.size()) ? scores[j] : 0.0;
                    cout << "  " << assessments[j]->getName() << ": " << sc << endl;
                }
            }
            if (c->getStatus() == CourseStatus::Finalized) {
                cout << "  Ortalama: " << e->getAverage()
                     << " | Harf Notu: " << e->getLetterGrade() << endl;
            }
        }
    }
    
    if(!found) cout << "Kayitli dersiniz yok." << endl;

    cout << "Toplam kredi: " << totalCredits(s->getID()) << "/" << s->getMaxCredits() << endl;
}

void Department::showInstructorCourses(int instructorID) const{
    bool found = false;
    for (size_t i = 0; i < courses.size(); i++) {
        Instructor* inst = courses[i]->getInstructor();
        if (inst != nullptr && inst->getID() == instructorID) {
            courses[i]->printProperties();
            found = true;
        }
    }

    if (!found) {
        std::cout << "Bu hoca icin atanmis ders yok." << std::endl;
    }
}

Course* Department::findInstructorCourse(int instructorID, int courseID) const{
    Course* c = findCourse(courseID);
    Instructor* inst = c->getInstructor();

    if(inst == nullptr || inst->getID() != instructorID) throw runtime_error("Erisim reddedildi! Yalnizca kendi derslerinizi yonetebilirsiniz.");

    return c;
}