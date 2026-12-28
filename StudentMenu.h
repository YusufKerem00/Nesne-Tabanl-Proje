// Dosya: StudentMenu.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Ogrenci menusu ve seceneklerini yoneten StudentMenu sinifi.

#ifndef STUDENTMENU_H
#define STUDENTMENU_H

#include "Menu.h"

class Student;

class StudentMenu : public Menu {
private:
    Student* student;

protected:
    void printOptions() const override;
    void handleChoice(int choice, bool& running) override;

public:
    StudentMenu(Student* student, Department& dept);
    ~StudentMenu() override {}
};

#endif