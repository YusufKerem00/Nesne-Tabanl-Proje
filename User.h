// Dosya: User.h
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Sisteme giris yapan tum kullanicilar icin soyut temel (abstract base) User sinifi.

#ifndef USER_H
#define USER_H

#include <string>

class Department;

class User{
    private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

    public:
    User(int userID,std::string name,std::string username,std::string password);
    virtual ~User() {}
    std::string getUsername() const;
    std::string getName() const;
    int getID() const;
    bool checkAccount(std::string user,std::string pass) const;
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif