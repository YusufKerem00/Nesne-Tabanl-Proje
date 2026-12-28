// Dosya: InstructorMenu.cpp
// Yazar: Emirhan Erginalp
// Tarih: 26.12.2026
// Aciklama: Ogretim elemani menusu seceneklerinin ve ders/not yonetimi islemlerinin gerceklemesi.

#include "InstructorMenu.h"
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iostream>
#include <string>

using namespace std;    

InstructorMenu::InstructorMenu(Instructor* instructor, Department& dept): Menu(dept), instructor(instructor) {}

void InstructorMenu::printOptions() const {
    cout << "\nOgretim Elemani Menusu" << endl;
    cout << "1. Derslerimi goster" << endl;
    cout << "2. Degerlendirme ekle" << endl;
    cout << "3. Notlandirma politikasini degistir" << endl;
    cout << "4. Not girisini baslat" << endl;
    cout << "5. Not gir" << endl;
    cout << "6. Notlari kesinlestir" << endl;
    cout << "7. Not listesini goster" << endl;
    cout << "8. Oturumu kapat" << endl;
}

void InstructorMenu::handleChoice(int choice, bool& running) {
    switch (choice) {
        case 1:
            dept.showInstructorCourses(instructor->getID());
            break;

        case 2: {
            int courseID = readInt("Ders kimligi: ");
            Course* c = dept.findInstructorCourse(instructor->getID(), courseID);

            int type = readInt("Degerlendirme turu (1. Sinav, 2. Odev, 3. Proje): ");
            if (type < 1 || type > 3) {
                cout << "Gecersiz degerlendirme turu!" << endl;
                break;
            }

            string name;
            cout << "Degerlendirme adi: ";
            getline(cin, name);
            double weight = readDouble("Agirlik: ");

            Assessment* a = nullptr;
            if (type == 1) {
                double minScore = readDouble("Minimum gecme notu: ");
                a = new Exam(name, weight, minScore);
            }
            else if (type == 2) {
                double maxScore = readDouble("Maksimum not: ");
                a = new Homework(name, weight, maxScore);
            }
            else {
                double bonusLimit = readDouble("Bonus siniri: ");
                a = new Project(name, weight, bonusLimit);
            }

            try {
                c->addAssessment(a);
            }
            catch (...) {
                delete a;
                throw;
            }

            cout << "Degerlendirme basariyla eklendi." << endl;
            break;
        }

        case 3: {
            int courseID = readInt("Ders kimligi: ");
            Course* c = dept.findInstructorCourse(instructor->getID(), courseID);

            int type = readInt("Politika turu (1. Harf Notu, 2. Gecti/Kaldi): ");
            GradingPolicy* p = nullptr;
            if (type == 1) {
                p = new LetterGrading();
            }
            else if (type == 2) {
                p = new PassFailGrading();
            }
            else {
                cout << "Gecersiz politika turu!" << endl;
                break;
            }

            try {
                c->setPolicy(p);
            }
            catch (...) {
                delete p;
                throw;
            }

            cout << "Notlandirma politikasi guncellendi." << endl;
            break;
        }

        case 4: {
            int courseID = readInt("Ders kimligi: ");
            Course* c = dept.findInstructorCourse(instructor->getID(), courseID);
            c->startGrading();
            cout << "Not girisi baslatildi." << endl;
            break;
        }

        case 5: {
            int courseID = readInt("Ders kimligi: ");
            Course* c = dept.findInstructorCourse(instructor->getID(), courseID);

            int studentID = readInt("Ogrenci numarasi: ");
            int index = readInt("Degerlendirme indeksi: ");
            double score = readDouble("Not: ");

            c->enterScore(studentID, index, score);
            cout << "Not basariyla girildi." << endl;
            break;
        }

        case 6: {
            int courseID = readInt("Ders kimligi: ");
            Course* c = dept.findInstructorCourse(instructor->getID(), courseID);
            c->finalizeGrades();
            cout << "Notlar kesinlestirildi." << endl;
            break;
        }

        case 7: {
            int courseID = readInt("Ders kimligi: ");
            Course* c = dept.findInstructorCourse(instructor->getID(), courseID);
            c->printGradeList();
            break;
        }

        case 8:
            cout << "Oturum kapatiliyor..." << endl;
            running = false;
            break;

        default:
            cout << "Gecersiz secim! Lutfen 1-8 arasi bir deger giriniz." << endl;
            break;
    }
}