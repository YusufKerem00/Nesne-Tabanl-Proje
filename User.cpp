// Dosya: User.cpp
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: User soyut sinifinin yapici ve temel uye fonksiyonlarinin gerceklemesi.

#include "User.h"

using namespace std;

User::User(int userID,std::string name,std::string username,std::string password){
    this->userID = userID;
    this->name = name;
    this->username = username;
    this->password = password;
}

string User::getUsername() const{
    return this->username;
}

string User::getName() const{
    return this->name;
}

int User::getID() const{
    return this->userID;
}

bool User::checkAccount(std::string user,std::string pass) const{
    return (this->username == user && this->password ==pass);
}