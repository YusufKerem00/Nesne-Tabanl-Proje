#include <iostream>
#include <exception>

#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "MainMenu.h"

int main()
{
    try {
        Department dept("Bilgisayar Muhendisligi");

        Instructor* inst1 = new Instructor("Dr.", 201, "Ahmet Yilmaz", "ayilmaz", "12345");
        dept.addUser(inst1);
        Instructor* inst2 = new Instructor("Prof. Dr.", 202, "Zeynep Kara", "zkara", "12345");
        dept.addUser(inst2);

        Student* s1 = new Student(30, 1001, "Ali Kaya", "akaya", "12345");
        dept.addUser(s1);
        Student* s2 = new Student(30, 1002, "Ayse Demir", "ademir", "12345");
        dept.addUser(s2);
        Student* s3 = new Student(10, 1003, "Mehmet Oz", "moz", "12345");
        dept.addUser(s3);
        Student* s4 = new Student(30, 1004, "Fatma Sahin", "fsahin", "12345");
        dept.addUser(s4);
        Student* s5 = new Student(30, 1005, "Can Arslan", "carslan", "12345");
        dept.addUser(s5);

        Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 3, inst1);
        dept.addCourse(c101);
        c101->addAssessment(new Exam("Vize", 30, 0));
        c101->addAssessment(new Homework("Odev", 20, 10));
        c101->addAssessment(new Exam("Final", 50, 40));
        c101->setPolicy(new LetterGrading());
        dept.enroll(s1, 101);
        dept.enroll(s2, 101);
        c101->startGrading();
        c101->enterScore(s1->getID(), 0, 70);
        c101->enterScore(s1->getID(), 1, 8);
        c101->enterScore(s1->getID(), 2, 60);
        c101->enterScore(s2->getID(), 0, 85);
        c101->enterScore(s2->getID(), 1, 10);
        c101->enterScore(s2->getID(), 2, 35);
        c101->finalizeGrades();

        Course* c102 = new Course(102, "Veri Yapilari", 4, 4, inst1);
        dept.addCourse(c102);
        c102->addAssessment(new Exam("Vize", 30, 0));
        c102->addAssessment(new Project("Proje", 30, 10));
        c102->addAssessment(new Exam("Final", 40, 40));
        c102->setPolicy(new LetterGrading());
        dept.enroll(s1, 102);
        dept.enroll(s3, 102);
        dept.enroll(s4, 102);
        c102->startGrading();
        c102->enterScore(s1->getID(), 0, 75);
        c102->enterScore(s1->getID(), 1, 90);
        c102->enterScore(s3->getID(), 0, 60);
        c102->enterScore(s3->getID(), 1, 80);

        Course* c103 = new Course(103, "Yazilim Muhendisligi", 3, 4, inst2);
        dept.addCourse(c103);
        c103->addAssessment(new Exam("Vize", 30, 0));
        c103->addAssessment(new Homework("Odev", 20, 20));
        c103->addAssessment(new Project("Proje", 50, 10));
        c103->setPolicy(new PassFailGrading());
        dept.enroll(s4, 103);
        dept.enroll(s5, 103);

        Course* c104 = new Course(104, "Bilgisayar Aglari", 4, 2, inst2);
        dept.addCourse(c104);
        c104->addAssessment(new Exam("Vize", 40, 0));
        c104->addAssessment(new Homework("Odev", 20, 10));
        c104->addAssessment(new Exam("Final", 40, 35));
        c104->setPolicy(new LetterGrading());
        dept.enroll(s3, 104);
        dept.enroll(s5, 104);

        std::cout << "==========================================================\n"
                  << "   " << dept.getName() << " Bolumu - Ders Yonetim Sistemi\n"
                  << "==========================================================\n"
                  << "Demo hesaplari (tum sifreler: 12345)\n"
                  << "----------------------------------------------------------\n"
                  << "Rol          ID    Ad Soyad                Kullanici Adi\n"
                  << "----------------------------------------------------------\n"
                  << "Ogr. Uyesi   201   Dr. Ahmet Yilmaz        ayilmaz\n"
                  << "Ogr. Uyesi   202   Prof. Dr. Zeynep Kara   zkara\n"
                  << "Ogrenci      1001  Ali Kaya                akaya\n"
                  << "Ogrenci      1002  Ayse Demir              ademir\n"
                  << "Ogrenci      1003  Mehmet Oz               moz\n"
                  << "Ogrenci      1004  Fatma Sahin             fsahin\n"
                  << "Ogrenci      1005  Can Arslan              carslan\n"
                  << "----------------------------------------------------------\n"
                  << "Dersler: 101 (Kesinlesti), 102 (Not Girisi),\n"
                  << "         103 (Acik), 104 (Acik, kontenjan dolu 2/2)\n"
                  << "==========================================================\n\n";

        MainMenu menu(dept);
        menu.run();
    } catch (const std::exception& ex) {
        std::cerr << "Beklenmeyen hata: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}