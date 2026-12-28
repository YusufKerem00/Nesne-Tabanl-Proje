#include "CollectionUtils.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "PassFailGrading.h"
#include "Student.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

int passed = 0;
int failed = 0;

void check(const std::string& name, bool ok) {
    if (ok) passed++;
    else failed++;
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << std::endl;
}

#define CHECK_THROWS(name, expr)                          \
    {                                                     \
        bool thrown = false;                              \
        try { expr; }                                     \
        catch (const std::exception&) { thrown = true; }  \
        check(name, thrown);                              \
    }

Instructor teacher("Dr.", 1, "Ayse Kaya", "ayse", "pw");
Student ali(30, 1001, "Ali Veli", "ali", "1");
Student can(30, 1002, "Can Demir", "can", "2");
Student ece(30, 1003, "Ece Ak", "ece", "3");

Course makeCourse() {
    Course c(101, "OOP", 4, 2, &teacher);
    c.addAssessment(new Exam("Midterm", 30));
    c.addAssessment(new Homework("Homework", 20, 10));
    c.addAssessment(new Exam("Final", 50, 40));
    return c;
}

void testUtils() {
    check("CourseStatus metni", std::string(courseStatustoString(CourseStatus::Open)) == "Acik");
    check("Yuvarlama", CollectionUtils::roundToTwoDecimals(89.996) == 90.0);

    std::vector<Course> courses;
    courses.push_back(makeCourse());
    check("findByID bulur", CollectionUtils::findByID(courses, 101) == &courses[0]);
    check("findByID bulamazsa nullptr", CollectionUtils::findByID(courses, 999) == nullptr);

    std::vector<int*> numbers;
    numbers.push_back(new int(5));
    check("containsPtr", CollectionUtils::containsPtr(numbers, numbers[0]));
    CollectionUtils::deleteAll(numbers);
    check("deleteAll bosaltir", numbers.empty());
}

void testEnrollment() {
    CHECK_THROWS("Bos ogrenci reddedilir", Enrollment(nullptr));

    Enrollment e(&ali);
    e.resetScores(2);
    e.setScore(0, 70);
    check("Puan kaydedilir", e.getScores()[0] == 70 && e.getScores()[1] == 0);
    CHECK_THROWS("Gecersiz puan sirasi", e.setScore(2, 50));

    e.setLetterGrade("BA");
    check("Harf notu", e.getLetterGrade() == "BA");
}

void testEnroll() {
    CHECK_THROWS("Gecersiz ders kodu", Course(0, "OOP", 4, 2, &teacher));

    Course c = makeCourse();
    c.enroll(&ali);
    CHECK_THROWS("Tekrar kayit reddedilir", c.enroll(&ali));
    c.enroll(&can);
    CHECK_THROWS("Kontenjan dolu", c.enroll(&ece));

    c.drop(1001);
    check("Ders birakma", !c.isEnrolled(1001) && c.isEnrolled(1002));
    CHECK_THROWS("Kayitsiz ogrenci birakamaz", c.drop(1001));
}

void testWeights() {
    Course c(102, "Fizik", 3, 5, &teacher);
    c.addAssessment(new Exam("Vize", 60));
    CHECK_THROWS("Agirlik 100'u gecemez", c.addAssessment(new Exam("Final", 50)));
    CHECK_THROWS("Ayni isim eklenemez", c.addAssessment(new Exam("Vize", 10)));
    CHECK_THROWS("Agirlik 100 degilse baslamaz", c.startGrading());

    c.addAssessment(new Exam("Final", 40));
    c.startGrading();
    check("Not girisi basladi", c.getStatus() == CourseStatus::Grading);
}

void testGrading() {
    Course c = makeCourse();
    c.enroll(&ali);
    c.enroll(&can);
    CHECK_THROWS("Open iken puan girilemez", c.enterScore(1001, 0, 50));

    c.startGrading();
    CHECK_THROWS("Grading iken kayit yapilamaz", c.enroll(&ece));
    CHECK_THROWS("Maksimumu asan puan", c.enterScore(1001, 1, 11));

    c.enterScore(1001, 0, 70);
    c.enterScore(1001, 1, 8);
    c.enterScore(1001, 2, 60);
    c.enterScore(1002, 0, 70);
    c.enterScore(1002, 1, 8);
    c.enterScore(1002, 2, 35);
    c.finalizeGrades();

    const Enrollment* e1 = c.findEnrollment(1001);
    const Enrollment* e2 = c.findEnrollment(1002);
    check("Ortalama 67, not DC", e1->getAverage() == 67.0 && e1->getLetterGrade() == "DC");
    check("Final 40 alti, not FF", e2->getAverage() == 54.5 && e2->getLetterGrade() == "FF");
    CHECK_THROWS("Kesinlesen not degismez", c.enterScore(1001, 0, 100));

    c.printGradeList();
}

void testCopyMove() {
    Course original = makeCourse();
    original.enroll(&ali);

    Course copy(original);
    original.drop(1001);
    original.setPolicy(new PassFailGrading());
    check("Kopya bagimsiz", copy.isEnrolled(1001) && copy.getPolicy()->getName() != original.getPolicy()->getName());
    check("Derin kopya", copy.getAssessments()[0] != original.getAssessments()[0]);

    Course assigned(103, "Diger", 2, 3, &teacher);
    assigned = copy;
    check("Kopya atama", assigned.getID() == 101 && assigned.getAssessments().size() == 3);

    Course moved(std::move(copy));
    check("Tasima kurucu", moved.getAssessments().size() == 3 && copy.getAssessments().empty());

    assigned = std::move(moved);
    check("Tasima atama", assigned.isEnrolled(1001) && moved.getPolicy() == nullptr);
}

int main() {
    testUtils();
    testEnrollment();
    testEnroll();
    testWeights();
    testGrading();
    testCopyMove();

    std::cout << "\nToplam: " << passed << "/" << passed + failed << " test basarili" << std::endl;
    return failed == 0 ? 0 : 1;
}
