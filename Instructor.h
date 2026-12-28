// Dosya: Instructor.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: User sinifindan miras alan ve ders veren ogretim elemani (Instructor) sinifi.

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"
#include <string>

class Instructor: public User{
    private:
    std::string title;

    public:
    Instructor(std::string title,int userID,std::string name,std::string username,std::string password);
    ~Instructor() override {}
    std::string getTitle() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif