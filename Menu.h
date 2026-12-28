// Dosya: Menu.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Tum menuler icin ortak dongu, hata yakalama ve girdi okuma islemlerini yonetir.

#ifndef MENU_H
#define MENU_H

#include <string>

class Department;

class Menu {
    protected:
    Department& dept;

    int readInt(const std::string& prompt) const;
    double readDouble(const std::string& prompt) const;
    virtual void printOptions() const = 0;
    virtual void handleChoice(int choice, bool& running) = 0;

    public:
    Menu(Department& dept);
    virtual ~Menu() {}
    void run();
};

#endif