// Dosya: Student.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: User sinifindan miras alan ve derslere kaydolan ogrenci (Student) sinifi.

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include <string>

class Student:public User{
    private:
    int maxCredits;

    public:
    Student(int maxCredits,int userID,std::string name,std::string username,std::string password);
    ~Student() override {}
    int getMaxCredits() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif