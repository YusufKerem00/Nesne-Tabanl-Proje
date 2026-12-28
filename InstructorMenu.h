// Dosya: InstructorMenu.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Ogretim elemani menusu ve seceneklerini yoneten InstructorMenu sinifi.

#ifndef INSTRUCTORMENU_H
#define INSTRUCTORMENU_H

#include "Menu.h"

class Instructor;

class InstructorMenu : public Menu {
private:
    Instructor* instructor;

protected:
    void printOptions() const override;
    void handleChoice(int choice, bool& running) override;

public:
    InstructorMenu(Instructor* instructor, Department& dept);
    ~InstructorMenu() override {}
};

#endif