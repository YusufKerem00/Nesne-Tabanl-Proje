// Dosya: MainMenu.cpp
// Yazar: Emirhan Erginalp
// Tarih: 28.12.2026
// Aciklama: Ana Menu ekraninin seceneklerini ve kullanici giris akisini yoneten sinif gerceklemesi.

#include "MainMenu.h"
#include "Department.h"
#include "User.h"
#include <iostream>
#include <string>

using namespace std;

MainMenu::MainMenu(Department& dept) : Menu(dept) {}

void MainMenu::printOptions() const{
    cout << "\nAna Menu" << endl;
    cout << "1. Giris yap" << endl;
    cout << "2. Dersleri listele" << endl;
    cout << "3. Cikis" << endl;
}

void MainMenu::handleChoice(int choice,bool& running){
    switch(choice){
        case 1:{
            string username,password;
            cout << "Kullanici adini giriniz: ";
            cin >> username;
            cout << "Sifreyi giriniz: ";
            cin >> password;
            cin.ignore(10000, '\n');
            
            User* u = dept.login(username,password);
            cout << "\nHos geldiniz, " << u->getName() << " (" << u->getRole() << ")" << endl;

            u->showMenu(dept);
            break;
        }
        
        case 2:
            dept.listCourses();
            break;
        
        case 3:
            cout << "Program kapatiliyor..." << endl;
            running = false;
            break; 
        
        default:
        cout << "Gecersiz secim! Lutfen 1-3 arasi bir deger giriniz." << endl;
        break;
    }
}