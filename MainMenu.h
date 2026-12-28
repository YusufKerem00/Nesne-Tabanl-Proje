// Dosya: MainMenu.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Uygulama acilisindaki Ana Menu sinifi.

#ifndef MAINMENU_H
#define MAINMENU_H

#include "Menu.h"

class MainMenu : public Menu {
protected:
    void printOptions() const override;
    void handleChoice(int choice, bool& running) override;

public:
    MainMenu(Department& dept);
    ~MainMenu() override {}
};

#endif