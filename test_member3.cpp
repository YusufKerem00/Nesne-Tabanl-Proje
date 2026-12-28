// Dosya: test_member3.cpp
// Yazar: Emirhan Erginalp
// Tarih: 28.12.2026
// Aciklama: User, Student, Instructor, Department ve Menu siniflari icin test programi.

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "MainMenu.h"
#include <iostream>
#include <exception>

using namespace std;

int main() {
    cout << "=== Uye 3 Test Programi ===" << endl;

    Department dept("Bilgisayar Muhendisligi");

    Student* s1 = new Student(10, 101, "Ali Kaya", "ali", "1234");
    Instructor* h1 = new Instructor("Dr.", 1, "Ayse Yilmaz", "ayse", "123");
    Instructor* h2 = new Instructor("Prof. Dr.", 2, "Mehmet Demir", "mehmet", "456");

    dept.addUser(s1);
    dept.addUser(h1);
    dept.addUser(h2);

    Course* c1 = new Course(201, "Nesne Tabanli Programlama", 6, 30, h1);
    Course* c2 = new Course(202, "Veri Yapilari", 4, 30, h1);
    Course* c3 = new Course(203, "Fizik", 3, 30, h2);

    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.addCourse(c3);

    cout << "\n--- 1. Kullanici ve Polimorfizm Testi ---" << endl;
    User* u = dept.login("ali", "1234");
    u->printProperties();
    cout << "Rol: " << u->getRole() << endl;
    cout << "Dogru giris testi (1 olmali): " << u->checkAccount("ali", "1234") << endl;
    cout << "Yanlis sifre testi (0 olmali): " << u->checkAccount("ali", "0000") << endl;

    h1->printProperties();

    cout << "\n--- 2. Hatali Giris ve Tekrar ID Testi ---" << endl;
    try {
        dept.login("ali", "yanlis");
    } catch (const exception& e) {
        cout << "Beklenen hata (login): " << e.what() << endl;
    }

    Student* kopyaOgrenci = new Student(20, 101, "Kopya", "kopya", "111");
    try {
        dept.addUser(kopyaOgrenci);
    } catch (const exception& e) {
        cout << "Beklenen hata (ayni userID): " << e.what() << endl;
        delete kopyaOgrenci;
    }

    cout << "\n--- 3. Kayit, Kredi Limiti ve Birakma Testi ---" << endl;
    dept.enroll(s1, 201);
    dept.enroll(s1, 202);
    cout << "Toplam kredi (10 olmali): " << dept.totalCredits(101) << endl;

    try {
        dept.enroll(s1, 201);
    } catch (const exception& e) {
        cout << "Beklenen hata (cift kayit): " << e.what() << endl;
    }

    try {
        dept.enroll(s1, 203);
    } catch (const exception& e) {
        cout << "Beklenen hata (kredi limiti): " << e.what() << endl;
    }

    dept.dropCourse(101, 202);
    dept.enroll(s1, 203);
    cout << "Birakma ve yeni kayit sonrasi kredi (9 olmali): " << dept.totalCredits(101) << endl;

    cout << "\n--- 4. Hoca Yetki ve Listeleme Testi ---" << endl;
    cout << "Tum dersler:" << endl;
    dept.listCourses();

    cout << "\nAyse hocanin dersleri:" << endl;
    dept.showInstructorCourses(1);

    try {
        dept.findInstructorCourse(1, 203);
    } catch (const exception& e) {
        cout << "Beklenen hata (baska hocanin dersi): " << e.what() << endl;
    }

    cout << "\n--- 5. Ogrenci Ders ve Not Goruntuleme Testi ---" << endl;
    c1->addAssessment(new Exam("Vize", 30, 0));
    c1->addAssessment(new Homework("Odev", 20, 10));
    c1->addAssessment(new Exam("Final", 50, 40));
    c1->startGrading();
    c1->enterScore(101, 0, 70);
    c1->enterScore(101, 1, 8);
    c1->enterScore(101, 2, 60);
    c1->finalizeGrades();

    dept.showStudentCourses(s1);

    char secim = 'h';
    cout << "\nAna Menuyu elle test etmek ister misiniz? (e/h): ";
    cin >> secim;
    if (secim == 'e' || secim == 'E') {
        MainMenu menu(dept);
        menu.run();
    }

    cout << "\nTestler tamamlandi." << endl;
    return 0;
}