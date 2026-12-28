// Dosya: Student.cpp
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Student sinifinin yapici, yikici ve uye fonksiyonlarinin gerceklemesi.

#include "Student.h"
#include "StudentMenu.h"
#include <iostream>

using namespace std;

Student::Student(int maxCredits,int userID,string name,string username,string password)
: User(userID,name,username,password){
    if(maxCredits < 1) maxCredits = 1;
    this->maxCredits = maxCredits;
}

int Student::getMaxCredits() const{
    return this->maxCredits;
}

string Student::getRole() const{
    return "Student";
}

void Student::showMenu(Department& dept){
    StudentMenu menu(this,dept);
    menu.run(); 
}

void Student::printProperties() const {
    cout << "ID: " << getID()
    << " | Isim: " << getName()
    << " | Rol: " << getRole()
    << " | Maks Kredi: " << maxCredits << endl;
}