// Dosya: StudentMenu.cpp
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Ogrenci menusu seceneklerinin ve ders kayit/not goruntuleme islemlerinin gerceklemesi.

#include "StudentMenu.h"
#include "Student.h"
#include "Department.h"
#include "Course.h"
#include <iostream>

using namespace std;

StudentMenu::StudentMenu(Student* student,Department& dept): Menu(dept), student(student) {}

void StudentMenu::printOptions() const{
cout << "\nOgrenci Menusu" << endl;
cout << "1. Dersleri listele" << endl;
cout << "2. Derse kaydol" << endl;
cout << "3. Dersi birak" << endl;
cout << "4. Derslerimi ve notlarimi goster" << endl;
cout << "5. Oturumu kapat" << endl;  
}

void StudentMenu::handleChoice(int choice,bool& running){
    switch(choice){
        case 1:
        dept.listCourses();
        break;

        case 2:{
        int courseID = readInt("Ders kimligi: ");
        dept.enroll(student, courseID);
        Course* c = dept.findCourse(courseID);

        cout << c->getID() << " " << c->getName() << " (" << c->getCredits() << " kredi) dersine kaydoldunuz." << endl;
        cout << "Toplam kredi: " << dept.totalCredits(student->getID()) << "/" << student->getMaxCredits() << endl;
        break;
        }

        case 3:{
            int courseID = readInt("Ders kimligi: ");
            dept.dropCourse(student->getID(),courseID);
            cout << "Ders basariyla birakildi." << endl;
            break;
        }

        case 4:
        dept.showStudentCourses(student);
        break;

        case 5:
        cout << "Oturum kapatiliyor..." << endl;
        running = false;
        break;

        default:
        cout << "Gecersiz secim! Lutfen 1-5 arasi bir deger giriniz." << endl;
        break;
    }
}