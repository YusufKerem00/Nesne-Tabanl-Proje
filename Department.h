// Dosya: Department.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Bolumdeki kullanicilari, dersleri ve aralarindaki islemleri yoneten Department sinifi.

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <vector>
#include <string>

class User;
class Student;
class Course;

class Department{

    private:
    template <typename T>
    T* findByID(const std::vector<T*>& list, int id) const {
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i]->getID() == id) {
            return list[i];
        }
    }
    return nullptr;
    }
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

    public:
    Department(std::string name);
    ~Department();
    std::string getName() const;
    void addUser(User* u);
    void addCourse(Course* c);
    
    User* login(std::string user,std::string pass) const;
    Course* findCourse(int courseID) const;
    void enroll(Student* s,int courseID);
    int totalCredits(int studentID) const;
    
    void dropCourse(int studentID,int courseID);
    void listCourses() const;
    void showStudentCourses(Student* s) const;
    void showInstructorCourses(int instructorID) const;
    Course* findInstructorCourse(int instructorID, int courseID) const;
};

#endif