// Dosya: Menu.cpp
// Yazar: Emirhan Erginalp
// Tarih: 28.12.2026
// Aciklama: Soyut Menu sinifinin ortak calistirma dongusu ve guvenli girdi okuma fonksiyonlari.

#include "Menu.h"
#include <iostream>
#include <exception>

using namespace std;

Menu::Menu(Department& dept): dept(dept){}

int Menu::readInt(const string& prompt) const{
    int value;
    while(true){
        cout << prompt;
        if(cin >> value){
            cin.ignore(10000, '\n');
            return value;
        }
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Gecersiz giris! Lutfen bir tam sayi giriniz." << endl;
    }
}

double Menu::readDouble(const string& prompt) const{
    double value;
    while(true){
        cout << prompt;
        if(cin >> value){
            cin.ignore(10000, '\n');
            return value;
        }
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Gecersiz giris! Lutfen gecerli bir sayi giriniz." << endl;
    }
}

void Menu::run(){
    bool running = true;
    while(running){
        printOptions();
        int choice =readInt("Seciminiz: ");
        
        try{
            handleChoice(choice,running);
        }
        catch (const exception& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
}