// Dosya: Instructor.cpp
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Instructor sinifinin yapici, yikici ve uye fonksiyonlarinin gerceklemesi.

#include "Instructor.h"
#include "InstructorMenu.h"
#include <iostream>

using namespace std;

Instructor::Instructor(string title,int userID,string name,string username,string password)
:User(userID,name,username,password){
    this->title = title;
}

string Instructor::getTitle() const{
    return this->title;
}

string Instructor::getRole() const{
    return "Instructor";
}

void Instructor::showMenu(Department& dept){
    InstructorMenu menu(this,dept);
    menu.run();
}

void Instructor::printProperties() const{
    cout << "ID: " << getID()
    << " | Unvan: " << getTitle()
    << " | Isim: " << getName()
    << " | Rol: " << getRole() << endl;
}