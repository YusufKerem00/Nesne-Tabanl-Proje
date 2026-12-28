/*
 * Dosya   : test_member3.cpp
 * Yazar   : Grup Uyesi 3 (Ad Soyad)
 * Tarih   : 26.12.2026
 * Aciklama: Grup Uyesi 3 siniflarinin birim testleri:
 *           User, Student, Instructor, Department, Menu.
 *           Menu testleri std::cin / std::cout rdbuf yonlendirmesi ile
 *           gercek konsol kullanilmadan yapilir.
 *
 * Derleme:
 *   g++ -std=c++14 -Wall -Wextra -pedantic -Isrc tests/test_member3.cpp
 *       src/Assessment.cpp src/Exam.cpp src/Homework.cpp src/Project.cpp
 *       src/GradingPolicy.cpp src/LetterGrading.cpp src/PassFailGrading.cpp
 *       src/Enrollment.cpp src/Course.cpp src/User.cpp src/Student.cpp
 *       src/Instructor.cpp src/Department.cpp src/Menu.cpp
 *       -o tests/test_member3.exe
 */

#include "Department.h"
#include "Instructor.h"
#include "Menu.h"
#include "Student.h"
#include "User.h"

#include "Course.h"
#include "Exam.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// ============================================================================
//                        Basit test calistirici (runner)
// ============================================================================
namespace {

int g_passed = 0;
int g_failed = 0;

class AssertionFailure : public std::runtime_error {
public:
    explicit AssertionFailure(const std::string& msg) : std::runtime_error(msg) {}
};

std::string makeMessage(const char* file, int line, const std::string& what) {
    std::ostringstream out;
    out << file << ":" << line << " -> " << what;
    return out.str();
}

void runTest(const char* name, void (*testFn)()) {
    try {
        testFn();
        ++g_passed;
        std::cout << "[PASS] " << name << "\n";
    } catch (const AssertionFailure& ex) {
        ++g_failed;
        std::cout << "[FAIL] " << name << "\n       " << ex.what() << "\n";
    } catch (const std::exception& ex) {
        ++g_failed;
        std::cout << "[FAIL] " << name << "\n       Beklenmeyen istisna: "
                  << ex.what() << "\n";
    } catch (...) {
        ++g_failed;
        std::cout << "[FAIL] " << name << "\n       Bilinmeyen istisna\n";
    }
}

int printSummary() {
    const int total = g_passed + g_failed;
    std::cout << "\n----------------------------------------\n"
              << "Toplam: " << g_passed << "/" << total << " test basarili";
    if (g_failed > 0) {
        std::cout << " (" << g_failed << " basarisiz)";
    }
    std::cout << "\n";
    return g_failed == 0 ? 0 : 1;
}

// std::cin'i verilen metne, std::cout'u bir tampona yonlendirir.
// RAII: yikicida (istisna olsa bile) orijinal tamponlar geri yuklenir ve
// std::cin uzerindeki EOF/fail bayraklari temizlenir.
class IoRedirect {
public:
    explicit IoRedirect(const std::string& input)
        : in(input), out(),
          oldIn(std::cin.rdbuf(in.rdbuf())),
          oldOut(std::cout.rdbuf(out.rdbuf())) {
        std::cin.clear();
    }
    ~IoRedirect() {
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
        std::cin.clear();
    }
    std::string output() const { return out.str(); }
private:
    IoRedirect(const IoRedirect&) = delete;
    IoRedirect& operator=(const IoRedirect&) = delete;
    std::istringstream in;
    std::ostringstream out;
    std::streambuf* oldIn;
    std::streambuf* oldOut;
};

// Sadece std::cout ciktisini yakalar.
class CoutCapture {
public:
    CoutCapture() : buffer(), oldBuf(std::cout.rdbuf(buffer.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(oldBuf); }
    std::string str() const { return buffer.str(); }
private:
    CoutCapture(const CoutCapture&) = delete;
    CoutCapture& operator=(const CoutCapture&) = delete;
    std::ostringstream buffer;
    std::streambuf* oldBuf;
};

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

int countOccurrences(const std::string& haystack, const std::string& needle) {
    int count = 0;
    std::string::size_type pos = haystack.find(needle);
    while (pos != std::string::npos) {
        ++count;
        pos = haystack.find(needle, pos + needle.size());
    }
    return count;
}

const double EPS = 1e-9;

} // namespace

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            throw AssertionFailure(makeMessage(__FILE__, __LINE__,           \
                                               "CHECK(" #cond ")"));         \
        }                                                                    \
    } while (0)

#define CHECK_NEAR(actual, expected, eps)                                    \
    do {                                                                     \
        const double a_ = (actual);                                          \
        const double e_ = (expected);                                        \
        if (!(std::fabs(a_ - e_) <= (eps))) {                                \
            std::ostringstream m_;                                           \
            m_ << "CHECK_NEAR(" #actual ") beklenen " << e_                  \
               << ", gelen " << a_;                                          \
            throw AssertionFailure(makeMessage(__FILE__, __LINE__, m_.str()));\
        }                                                                    \
    } while (0)

#define CHECK_EQ_STR(actual, expected)                                       \
    do {                                                                     \
        const std::string a_ = (actual);                                     \
        const std::string e_ = (expected);                                   \
        if (a_ != e_) {                                                      \
            throw AssertionFailure(makeMessage(__FILE__, __LINE__,           \
                "CHECK_EQ_STR(" #actual ") beklenen \"" + e_ +               \
                "\", gelen \"" + a_ + "\""));                                \
        }                                                                    \
    } while (0)

#define CHECK_THROWS(ExType, expr)                                           \
    do {                                                                     \
        bool caught_ = false;                                                \
        std::string other_;                                                  \
        try {                                                                \
            (void)(expr);                                                    \
        } catch (const ExType&) {                                            \
            caught_ = true;                                                  \
        } catch (const std::exception& ex_) {                                \
            other_ = ex_.what();                                             \
        } catch (...) {                                                      \
            other_ = "bilinmeyen";                                           \
        }                                                                    \
        if (!caught_) {                                                      \
            throw AssertionFailure(makeMessage(__FILE__, __LINE__,           \
                "CHECK_THROWS(" #ExType ", " #expr ") " +                    \
                (other_.empty() ? std::string("istisna firlatilmadi")        \
                                : "farkli istisna: " + other_)));            \
        }                                                                    \
    } while (0)

#define CHECK_NO_THROW(expr)                                                 \
    do {                                                                     \
        try {                                                                \
            (void)(expr);                                                    \
        } catch (const std::exception& ex_) {                                \
            throw AssertionFailure(makeMessage(__FILE__, __LINE__,           \
                "CHECK_NO_THROW(" #expr ") istisna: " +                      \
                std::string(ex_.what())));                                   \
        }                                                                    \
    } while (0)

// ============================================================================
//                      Ortak test verileri / yardimcilar
// ============================================================================
namespace {

// Yikici cagrilarini sayan ogrenci: Department'in sahiplik/silme
// davranisini (bellek sizintisi ve cift silme olmamasi) dogrulamak icin.
class TrackedStudent : public Student {
public:
    static int destroyed;
    TrackedStudent(int id, const std::string& name, const std::string& user,
                   const std::string& pass, int maxCredits = 30)
        : Student(id, name, user, pass, maxCredits) {}
    ~TrackedStudent() override { ++destroyed; }
};
int TrackedStudent::destroyed = 0;

class TrackedInstructor : public Instructor {
public:
    static int destroyed;
    TrackedInstructor(int id, const std::string& name, const std::string& user,
                      const std::string& pass, const std::string& title)
        : Instructor(id, name, user, pass, title) {}
    ~TrackedInstructor() override { ++destroyed; }
};
int TrackedInstructor::destroyed = 0;

// Standart bolum kurulumu:
//   Egitmen 1 (ayse) -> 101 (6 kredi), 103 (4 kredi)
//   Egitmen 2 (mehmet) -> 102 (5 kredi)
//   Ogrenci 1001 (ali, maxCredits = 10), Ogrenci 1002 (veli, maxCredits = 30)
struct Fixture {
    Department dept;
    Instructor* ins1;
    Instructor* ins2;
    Student* ali;
    Student* veli;

    Fixture() : dept("Bilgisayar Muhendisligi"), ins1(nullptr), ins2(nullptr),
                ali(nullptr), veli(nullptr) {
        ins1 = new Instructor(1, "Ayse Kaya", "ayse", "pw1", "Dr.");
        dept.addUser(ins1);
        ins2 = new Instructor(2, "Mehmet Oz", "mehmet", "pw2", "Prof. Dr.");
        dept.addUser(ins2);
        ali = new Student(1001, "Ali Veli", "ali", "1234", 10);
        dept.addUser(ali);
        veli = new Student(1002, "Veli Can", "veli", "5678");
        dept.addUser(veli);
        dept.addCourse(Course(101, "Nesne Yonelimli Programlama", 6, 5, ins1));
        dept.addCourse(Course(102, "Veri Yapilari", 5, 5, ins2));
        dept.addCourse(Course(103, "Algoritmalar", 4, 1, ins1));
    }
};

} // namespace

// ============================================================================
//                       USER / STUDENT / INSTRUCTOR
// ============================================================================

void test_student_construction_and_getters() {
    Student s(1001, "Ali Veli", "ali", "1234", 24);
    CHECK(s.getID() == 1001);
    CHECK_EQ_STR(s.getName(), "Ali Veli");
    CHECK_EQ_STR(s.getUsername(), "ali");
    CHECK(s.getMaxCredits() == 24);
    CHECK_EQ_STR(s.getRole(), "Student");
}

void test_student_default_max_credits() {
    Student s(1001, "Ali Veli", "ali", "1234");
    CHECK(s.getMaxCredits() == 30);
    Student one(1002, "Bir Kredi", "bir", "x", 1);   // en kucuk gecerli
    CHECK(one.getMaxCredits() == 1);
}

void test_instructor_construction_and_getters() {
    Instructor i(5, "Ayse Kaya", "ayse", "pw", "Prof. Dr.");
    CHECK(i.getID() == 5);
    CHECK_EQ_STR(i.getName(), "Ayse Kaya");
    CHECK_EQ_STR(i.getUsername(), "ayse");
    CHECK_EQ_STR(i.getTitle(), "Prof. Dr.");
    CHECK_EQ_STR(i.getRole(), "Instructor");
}

void test_user_invalid_arguments() {
    CHECK_THROWS(std::invalid_argument, Student(0, "Ali", "ali", "p"));
    CHECK_THROWS(std::invalid_argument, Student(-1, "Ali", "ali", "p"));
    CHECK_THROWS(std::invalid_argument, Student(1, "", "ali", "p"));
    CHECK_THROWS(std::invalid_argument, Student(1, "Ali", "", "p"));
    CHECK_THROWS(std::invalid_argument, Student(1, "Ali", "ali", ""));
    CHECK_THROWS(std::invalid_argument, Student(1, "Ali", "ali", "p", 0));
    CHECK_THROWS(std::invalid_argument, Student(1, "Ali", "ali", "p", -5));

    CHECK_THROWS(std::invalid_argument, Instructor(0, "Ayse", "ayse", "p", "Dr."));
    CHECK_THROWS(std::invalid_argument, Instructor(1, "", "ayse", "p", "Dr."));
    CHECK_THROWS(std::invalid_argument, Instructor(1, "Ayse", "", "p", "Dr."));
    CHECK_THROWS(std::invalid_argument, Instructor(1, "Ayse", "ayse", "", "Dr."));
    CHECK_THROWS(std::invalid_argument, Instructor(1, "Ayse", "ayse", "p", ""));
}

void test_user_check_account() {
    Student s(1001, "Ali Veli", "ali", "1234");
    CHECK(s.checkAccount("ali", "1234"));
    CHECK(!s.checkAccount("ali", "12345"));
    CHECK(!s.checkAccount("ali", "123"));
    CHECK(!s.checkAccount("veli", "1234"));
    CHECK(!s.checkAccount("1234", "ali"));      // yer degistirmis
    CHECK(!s.checkAccount("ALI", "1234"));      // buyuk/kucuk harf duyarli
    CHECK(!s.checkAccount("ali ", "1234"));     // fazladan bosluk
    CHECK(!s.checkAccount("", ""));
}

void test_user_polymorphic_role_and_virtual_destructor() {
    TrackedStudent::destroyed = 0;
    TrackedInstructor::destroyed = 0;

    std::vector<User*> users;
    users.push_back(new TrackedStudent(1001, "Ali", "ali", "1"));
    users.push_back(new TrackedInstructor(1, "Ayse", "ayse", "2", "Dr."));

    CHECK_EQ_STR(users[0]->getRole(), "Student");
    CHECK_EQ_STR(users[1]->getRole(), "Instructor");
    CHECK(dynamic_cast<Student*>(users[0]) != nullptr);
    CHECK(dynamic_cast<Instructor*>(users[0]) == nullptr);
    CHECK(dynamic_cast<Instructor*>(users[1]) != nullptr);

    // Temel sinif isaretcisi ile silme -> turemis yikici calismali.
    for (std::size_t i = 0; i < users.size(); ++i) {
        delete users[i];
    }
    CHECK(TrackedStudent::destroyed == 1);
    CHECK(TrackedInstructor::destroyed == 1);
}

void test_user_print_properties() {
    Student s(1001, "Ali Veli", "ali", "1234", 24);
    Instructor i(5, "Ayse Kaya", "ayse", "pw", "Dr.");
    std::string out;
    {
        CoutCapture cap;
        const User& us = s;
        const User& ui = i;
        us.printProperties();
        ui.printProperties();
        out = cap.str();
    }
    CHECK(contains(out, "Ogrenci (Student)"));
    CHECK(contains(out, "Azami Kredi  : 24"));
    CHECK(contains(out, "Ogretim Elemani (Instructor)"));
    CHECK(contains(out, "Unvan        : Dr."));
    CHECK(!contains(out, "1234"));   // sifre ekrana yazilmamali
}

// ============================================================================
//                         DEPARTMENT: addUser
// ============================================================================

void test_department_invalid_name() {
    CHECK_THROWS(std::invalid_argument, Department(""));
    Department d("Fizik");
    CHECK_EQ_STR(d.getName(), "Fizik");
    CHECK(d.getUsers().empty());
    CHECK(d.getCourses().empty());
}

void test_department_add_user_duplicates_rejected_without_leak() {
    TrackedStudent::destroyed = 0;
    TrackedInstructor::destroyed = 0;
    {
        Department d("Bilgisayar");
        TrackedStudent* first = new TrackedStudent(1001, "Ali", "ali", "1");
        d.addUser(first);
        CHECK(d.getUsers().size() == 1u);

        // Ayni ID -> red, yeni nesne silinir (sizinti yok).
        CHECK_THROWS(std::invalid_argument,
                     d.addUser(new TrackedStudent(1001, "Baska", "baska", "2")));
        CHECK(TrackedStudent::destroyed == 1);
        CHECK(d.getUsers().size() == 1u);

        // Ayni kullanici adi -> red, yeni nesne silinir.
        CHECK_THROWS(std::invalid_argument,
                     d.addUser(new TrackedStudent(1002, "Ali 2", "ali", "3")));
        CHECK(TrackedStudent::destroyed == 2);
        CHECK(d.getUsers().size() == 1u);

        // Farkli rol ama ayni ID -> red.
        CHECK_THROWS(std::invalid_argument,
                     d.addUser(new TrackedInstructor(1001, "Hoca", "hoca", "4", "Dr.")));
        CHECK(TrackedInstructor::destroyed == 1);

        // Ayni isaretci tekrar -> red, sahiplik ALINMAZ (cift silme yok).
        CHECK_THROWS(std::invalid_argument, d.addUser(first));
        CHECK(TrackedStudent::destroyed == 2);
        CHECK(d.getUsers().size() == 1u);
        CHECK(d.getUsers()[0] == first);
        CHECK_EQ_STR(first->getName(), "Ali");   // hala gecerli

        // nullptr -> red.
        CHECK_THROWS(std::invalid_argument, d.addUser(nullptr));

        // Gecerli ikinci kullanici.
        d.addUser(new TrackedInstructor(1, "Ayse", "ayse", "5", "Dr."));
        CHECK(d.getUsers().size() == 2u);
    }
    // Department yikicisi sahip oldugu kullanicilari tam bir kez siler.
    CHECK(TrackedStudent::destroyed == 3);
    CHECK(TrackedInstructor::destroyed == 2);
}

// ============================================================================
//                         DEPARTMENT: login
// ============================================================================

void test_department_login_valid() {
    Fixture f;
    User* u = f.dept.login("ali", "1234");
    CHECK(u == f.ali);
    CHECK_EQ_STR(u->getRole(), "Student");

    User* i = f.dept.login("mehmet", "pw2");
    CHECK(i == f.ins2);
    CHECK_EQ_STR(i->getRole(), "Instructor");
}

void test_department_login_invalid() {
    Fixture f;
    CHECK_THROWS(std::runtime_error, f.dept.login("ali", "wrong"));
    CHECK_THROWS(std::runtime_error, f.dept.login("yok", "1234"));
    CHECK_THROWS(std::runtime_error, f.dept.login("", ""));
    CHECK_THROWS(std::runtime_error, f.dept.login("ALI", "1234"));
    CHECK_THROWS(std::runtime_error, f.dept.login("ali", "pw1"));  // baskasinin sifresi
    Department empty("Bos");
    CHECK_THROWS(std::runtime_error, empty.login("ali", "1234"));
}

// ============================================================================
//                 DEPARTMENT: addCourse / findCourse / erisim
// ============================================================================

void test_department_add_course_rules() {
    Fixture f;
    CHECK(f.dept.getCourses().size() == 3u);

    // Ayni ders kodu -> red.
    CHECK_THROWS(std::invalid_argument,
                 f.dept.addCourse(Course(101, "Kopya", 3, 5, f.ins1)));
    // Bolumde kayitli olmayan egitmen -> red.
    Instructor outsider(99, "Disaridan", "dis", "p", "Dr.");
    CHECK_THROWS(std::invalid_argument,
                 f.dept.addCourse(Course(104, "Yabanci", 3, 5, &outsider)));
    CHECK(f.dept.getCourses().size() == 3u);
}

void test_department_find_course() {
    Fixture f;
    Course* c = f.dept.findCourse(102);
    CHECK(c != nullptr);
    CHECK(c->getID() == 102);
    CHECK_EQ_STR(c->getName(), "Veri Yapilari");
    CHECK_THROWS(std::out_of_range, f.dept.findCourse(999));
    CHECK_THROWS(std::out_of_range, f.dept.findCourse(0));
    CHECK_THROWS(std::out_of_range, f.dept.findCourse(-101));

    const Department& cd = f.dept;
    const Course* cc = cd.findCourse(101);
    CHECK(cc->getInstructor() == f.ins1);
    CHECK_THROWS(std::out_of_range, cd.findCourse(999));
}

void test_department_find_course_for_instructor() {
    Fixture f;
    Course* own = f.dept.findCourseForInstructor(101, f.ins1->getID());
    CHECK(own == f.dept.findCourse(101));
    CHECK(f.dept.findCourseForInstructor(102, f.ins2->getID()) == f.dept.findCourse(102));

    // Baska egitmenin dersine erisim reddedilir (exception).
    CHECK_THROWS(std::runtime_error, f.dept.findCourseForInstructor(102, f.ins1->getID()));
    CHECK_THROWS(std::runtime_error, f.dept.findCourseForInstructor(101, f.ins2->getID()));
    CHECK_THROWS(std::runtime_error, f.dept.findCourseForInstructor(101, f.ali->getID()));
    // Olmayan ders.
    CHECK_THROWS(std::out_of_range, f.dept.findCourseForInstructor(999, f.ins1->getID()));
}

// ============================================================================
//              DEPARTMENT: enroll / drop / KURAL 2 (kredi limiti)
// ============================================================================

void test_department_enroll_invalid_inputs() {
    Fixture f;
    Student outsider(5555, "Misafir", "misafir", "p");
    CHECK_THROWS(std::invalid_argument, f.dept.enroll(nullptr, 101));
    CHECK_THROWS(std::invalid_argument, f.dept.enroll(&outsider, 101));
    CHECK_THROWS(std::out_of_range, f.dept.enroll(f.ali, 999));
    CHECK(f.dept.totalCredits(1001) == 0);
    CHECK(!f.dept.findCourse(101)->isEnrolled(5555));
}

void test_rule2_credit_limit_enforced() {
    Fixture f;   // ali: maxCredits = 10
    CHECK(f.dept.totalCredits(1001) == 0);

    f.dept.enroll(f.ali, 101);                     // 0 + 6 = 6 <= 10
    CHECK(f.dept.totalCredits(1001) == 6);

    // 6 + 5 = 11 > 10 -> red, state degismez.
    CHECK_THROWS(std::runtime_error, f.dept.enroll(f.ali, 102));
    CHECK(f.dept.totalCredits(1001) == 6);
    CHECK(!f.dept.findCourse(102)->isEnrolled(1001));
    CHECK(f.dept.findCourse(102)->getEnrollments().empty());

    // 6 + 4 = 10 == 10 -> sinirda kabul.
    CHECK_NO_THROW(f.dept.enroll(f.ali, 103));
    CHECK(f.dept.totalCredits(1001) == 10);
}

void test_rule2_drop_frees_credits_and_allows_reenroll() {
    Fixture f;
    f.dept.enroll(f.ali, 101);                      // 6
    CHECK_THROWS(std::runtime_error, f.dept.enroll(f.ali, 102));

    f.dept.drop(1001, 101);                         // kredi serbest
    CHECK(f.dept.totalCredits(1001) == 0);
    CHECK(!f.dept.findCourse(101)->isEnrolled(1001));

    CHECK_NO_THROW(f.dept.enroll(f.ali, 102));     // 5
    CHECK(f.dept.totalCredits(1001) == 5);
    CHECK_THROWS(std::runtime_error, f.dept.enroll(f.ali, 101));   // 5 + 6 = 11
    CHECK(f.dept.totalCredits(1001) == 5);

    CHECK_NO_THROW(f.dept.enroll(f.ali, 103));     // 5 + 4 = 9
    CHECK(f.dept.totalCredits(1001) == 9);
}

void test_rule2_single_course_exceeding_limit() {
    Fixture f;
    Student* tiny = new Student(2000, "Az Kredi", "az", "p", 3);
    f.dept.addUser(tiny);
    CHECK_THROWS(std::runtime_error, f.dept.enroll(tiny, 103));    // 4 > 3
    CHECK(f.dept.totalCredits(2000) == 0);
}

void test_rule2_credits_are_per_student() {
    Fixture f;
    f.dept.enroll(f.ali, 101);
    f.dept.enroll(f.veli, 101);
    f.dept.enroll(f.veli, 102);
    CHECK(f.dept.totalCredits(1001) == 6);
    CHECK(f.dept.totalCredits(1002) == 11);
    CHECK(f.dept.totalCredits(9999) == 0);
}

void test_department_enroll_course_rules_delegated() {
    Fixture f;
    // Kontenjan (103: kapasite 1).
    f.dept.enroll(f.veli, 103);
    CHECK_THROWS(std::runtime_error, f.dept.enroll(f.ali, 103));
    CHECK(f.dept.totalCredits(1001) == 0);

    // Tekrar kayit -> logic_error, kredi degismez.
    CHECK_THROWS(std::logic_error, f.dept.enroll(f.veli, 103));
    CHECK(f.dept.totalCredits(1002) == 4);
    CHECK(f.dept.findCourse(103)->getEnrollments().size() == 1u);
}

void test_department_drop_errors_and_state() {
    Fixture f;
    CHECK_THROWS(std::out_of_range, f.dept.drop(1001, 101));   // kayitli degil
    CHECK_THROWS(std::out_of_range, f.dept.drop(1001, 999));   // ders yok

    f.dept.enroll(f.ali, 101);
    Course* c = f.dept.findCourseForInstructor(101, f.ins1->getID());
    c->addAssessment(new Exam("Final", 100.0));
    c->startGrading();

    // Not girisi basladiktan sonra birakma yapilamaz; kredi korunur.
    CHECK_THROWS(std::logic_error, f.dept.drop(1001, 101));
    CHECK(f.dept.totalCredits(1001) == 6);
    // Grading durumundaki derse kayit yapilamaz.
    CHECK_THROWS(std::logic_error, f.dept.enroll(f.veli, 101));
}

void test_department_print_all_courses() {
    Fixture f;
    f.dept.enroll(f.ali, 101);
    std::string out;
    {
        CoutCapture cap;
        f.dept.printAllCourses();
        out = cap.str();
    }
    CHECK(contains(out, "Bilgisayar Muhendisligi"));
    CHECK(contains(out, "Nesne Yonelimli Programlama"));
    CHECK(contains(out, "Veri Yapilari"));
    CHECK(contains(out, "1/5"));
    CHECK(contains(out, "Prof. Dr. Mehmet Oz"));

    Department empty("Bos Bolum");
    {
        CoutCapture cap;
        empty.printAllCourses();
        out = cap.str();
    }
    CHECK(contains(out, "(Ders yok)"));
}

// ============================================================================
//                       MENU: showAndGetChoice
// ============================================================================

namespace {
Menu makeThreeOptionMenu() {
    Menu m("Test Menusu");
    m.addOption("Birinci");
    m.addOption("Ikinci");
    m.addOption("Ucuncu");
    return m;
}
} // namespace

void test_menu_valid_choice_and_display() {
    Menu m = makeThreeOptionMenu();
    int choice = 0;
    std::string out;
    {
        IoRedirect io("2\n");
        choice = m.showAndGetChoice();
        out = io.output();
    }
    CHECK(choice == 2);
    CHECK(contains(out, "===== Test Menusu ====="));
    CHECK(contains(out, "1. Birinci"));
    CHECK(contains(out, "3. Ucuncu"));
    CHECK(!contains(out, "Gecersiz"));
}

void test_menu_rejects_invalid_then_accepts() {
    Menu m = makeThreeOptionMenu();
    int choice = 0;
    std::string out;
    {
        // harf, 0, aralik disi, bos satir, negatif, ondalik, sayi+harf, tasma
        IoRedirect io("abc\n0\n4\n\n-1\n1.5\n2abc\n99999999999999\n 3 \n");
        choice = m.showAndGetChoice();
        out = io.output();
    }
    CHECK(choice == 3);
    CHECK(countOccurrences(out, "Gecersiz secim") == 8);
}

void test_menu_eof_returns_minus_one() {
    Menu m = makeThreeOptionMenu();
    int c1 = 0;
    int c2 = 0;
    {
        IoRedirect io("");
        c1 = m.showAndGetChoice();
    }
    {
        IoRedirect io("x\n7\n");   // gecersizler, sonra EOF
        c2 = m.showAndGetChoice();
    }
    CHECK(c1 == -1);
    CHECK(c2 == -1);
}

void test_menu_handles_windows_line_endings() {
    Menu m = makeThreeOptionMenu();
    int choice = 0;
    {
        IoRedirect io("1\r\n");
        choice = m.showAndGetChoice();
    }
    CHECK(choice == 1);
}

void test_menu_without_options_never_accepts() {
    Menu m("Bos Menu");
    int choice = 0;
    std::string out;
    {
        IoRedirect io("1\n0\n");
        choice = m.showAndGetChoice();
        out = io.output();
    }
    CHECK(choice == -1);
    CHECK(countOccurrences(out, "Gecersiz secim") == 2);
}

// ============================================================================
//                    MENU: readInt / readDouble / readLine
// ============================================================================

void test_menu_read_int() {
    int a = 0;
    int b = 0;
    int c = 0;
    std::string out;
    {
        IoRedirect io("42\n-7\nabc\n\n3.5\n12x\n  15  \n");
        a = Menu::readInt("Sayi: ");
        b = Menu::readInt("Sayi: ");
        c = Menu::readInt("Sayi: ");
        out = io.output();
    }
    CHECK(a == 42);
    CHECK(b == -7);
    CHECK(c == 15);
    CHECK(countOccurrences(out, "Gecersiz giris") == 4);
    CHECK(countOccurrences(out, "Sayi: ") == 7);
}

void test_menu_read_int_overflow_and_eof() {
    int v = 0;
    {
        IoRedirect io("99999999999999999999\n2147483647\n");
        v = Menu::readInt("> ");
    }
    CHECK(v == std::numeric_limits<int>::max());

    {
        IoRedirect io("");
        CHECK_THROWS(std::runtime_error, Menu::readInt("> "));
    }
    {
        IoRedirect io("abc\n");   // gecersiz, sonra EOF
        CHECK_THROWS(std::runtime_error, Menu::readInt("> "));
    }
}

void test_menu_read_double() {
    double a = 0.0;
    double b = 0.0;
    double c = 0.0;
    double d = 0.0;
    std::string out;
    {
        IoRedirect io("75.5\n1e2\nabc\n12.5kg\n\n3.25\n -8 \n");
        a = Menu::readDouble("Puan: ");
        b = Menu::readDouble("Puan: ");
        c = Menu::readDouble("Puan: ");
        d = Menu::readDouble("Puan: ");
        out = io.output();
    }
    CHECK_NEAR(a, 75.5, EPS);
    CHECK_NEAR(b, 100.0, EPS);
    CHECK_NEAR(c, 3.25, EPS);
    CHECK_NEAR(d, -8.0, EPS);
    CHECK(countOccurrences(out, "Gecersiz giris") == 3);

    {
        IoRedirect io("");
        CHECK_THROWS(std::runtime_error, Menu::readDouble("Puan: "));
    }
}

void test_menu_read_line() {
    std::string a;
    std::string b;
    std::string c;
    std::string out;
    {
        IoRedirect io("Vize Sinavi\n\nabc\r\n");
        a = Menu::readLine("Ad: ");
        b = Menu::readLine("Ad: ");
        c = Menu::readLine("Ad: ");
        out = io.output();
    }
    CHECK_EQ_STR(a, "Vize Sinavi");   // ic bosluklar korunur
    CHECK_EQ_STR(b, "");              // bos satir gecerli metin
    CHECK_EQ_STR(c, "abc");           // '\r' silinir
    CHECK(countOccurrences(out, "Ad: ") == 3);

    {
        IoRedirect io("");
        CHECK_THROWS(std::runtime_error, Menu::readLine("Ad: "));
    }
}

void test_io_redirect_restores_cin_state() {
    {
        IoRedirect io("");
        CHECK_THROWS(std::runtime_error, Menu::readInt("> "));
    }
    // EOF sonrasi std::cin temizlenmis olmali; yeni yonlendirme calisir.
    int v = 0;
    {
        IoRedirect io("5\n");
        v = Menu::readInt("> ");
    }
    CHECK(v == 5);
    CHECK(std::cin.good());
}

// ============================================================================
//              MENU entegrasyonu: Student / Instructor showMenu
// ============================================================================

void test_student_menu_enroll_with_credit_rule() {
    Fixture f;
    std::string out;
    {
        // 2 -> 101 kayit (6), 2 -> 102 red (11 > 10), 4 -> derslerim, 5 -> cikis
        IoRedirect io("2\n101\n2\n102\n4\n5\n");
        f.ali->showMenu(f.dept);
        out = io.output();
    }
    CHECK(contains(out, "Kayit basarili: 101"));
    CHECK(contains(out, "Hata: Kredi limiti asiliyor"));
    CHECK(contains(out, "Toplam kredi: 6/10"));
    CHECK(contains(out, "Oturum kapatildi."));
    CHECK(f.dept.totalCredits(1001) == 6);
    CHECK(!f.dept.findCourse(102)->isEnrolled(1001));
}

void test_student_menu_invalid_inputs_and_drop() {
    Fixture f;
    std::string out;
    {
        IoRedirect io("abc\n9\n2\nxyz\n101\n3\n101\n5\n");
        f.ali->showMenu(f.dept);
        out = io.output();
    }
    CHECK(contains(out, "Gecersiz secim"));
    CHECK(contains(out, "Gecersiz giris"));
    CHECK(contains(out, "Kayit basarili: 101"));
    CHECK(contains(out, "Ders birakildi: 101"));
    CHECK(f.dept.totalCredits(1001) == 0);
}

void test_student_menu_eof_mid_input_is_safe() {
    Fixture f;
    std::string out;
    {
        IoRedirect io("2\n");   // ders kodu sorulurken giris biter
        f.ali->showMenu(f.dept);
        out = io.output();
    }
    CHECK(contains(out, "Hata: Giris akisi sona erdi."));
    CHECK(contains(out, "Oturum kapatildi."));
    CHECK(f.dept.totalCredits(1001) == 0);
}

void test_student_menu_unknown_course() {
    Fixture f;
    std::string out;
    {
        IoRedirect io("2\n999\n5\n");
        f.ali->showMenu(f.dept);
        out = io.output();
    }
    CHECK(contains(out, "Hata: Ders bulunamadi: 999"));
    CHECK(f.dept.totalCredits(1001) == 0);
}

void test_instructor_menu_cannot_touch_other_course() {
    Fixture f;
    std::string out;
    {
        // ins1, ins2'nin 102 dersinde not girisini baslatmaya calisir.
        IoRedirect io("4\n102\n8\n");
        f.ins1->showMenu(f.dept);
        out = io.output();
    }
    CHECK(contains(out, "Hata: Bu ders size ait degil"));
    CHECK(f.dept.findCourse(102)->getStatus() == CourseStatus::Open);
}

void test_instructor_menu_add_assessment_and_start_grading() {
    Fixture f;
    std::string out;
    {
        // 2: degerlendirme ekle -> ders 101, tur 1 (Exam), ad, agirlik 100, min 40
        // 4: not girisini baslat -> ders 101; 8: cikis
        IoRedirect io("2\n101\n1\nFinal Sinavi\n100\n40\n4\n101\n8\n");
        f.ins1->showMenu(f.dept);
        out = io.output();
    }
    const Course* c = f.dept.findCourse(101);
    CHECK(c->getAssessments().size() == 1u);
    CHECK_EQ_STR(c->getAssessments()[0]->getName(), "Final Sinavi");
    CHECK_EQ_STR(c->getAssessments()[0]->getType(), "Exam");
    CHECK(c->getStatus() == CourseStatus::Grading);
    CHECK(contains(out, "Not girisi baslatildi"));
}

void test_instructor_menu_invalid_assessment_does_not_change_state() {
    Fixture f;
    std::string out;
    {
        // Gecersiz tur (5) ve gecersiz agirlik (150) -> hata, state degismez.
        IoRedirect io("2\n101\n5\n2\n101\n2\nOdev\n150\n10\n8\n");
        f.ins1->showMenu(f.dept);
        out = io.output();
    }
    CHECK(contains(out, "Hata: Gecersiz degerlendirme turu."));
    CHECK(countOccurrences(out, "Hata:") == 2);
    CHECK(f.dept.findCourse(101)->getAssessments().empty());
}

// ============================================================================
//                                  MAIN
// ============================================================================

int main() {
    std::cout << "===== Grup Uyesi 3 Birim Testleri =====\n\n";

    // User / Student / Instructor
    runTest("Student: kurulum ve getter'lar", test_student_construction_and_getters);
    runTest("Student: varsayilan maxCredits = 30", test_student_default_max_credits);
    runTest("Instructor: kurulum ve getTitle", test_instructor_construction_and_getters);
    runTest("User: gecersiz argumanlar -> invalid_argument", test_user_invalid_arguments);
    runTest("User: checkAccount", test_user_check_account);
    runTest("User: polimorfik getRole ve sanal yikici", test_user_polymorphic_role_and_virtual_destructor);
    runTest("User: printProperties ciktisi", test_user_print_properties);

    // Department: kullanicilar
    runTest("Department: gecersiz ad / bos bolum", test_department_invalid_name);
    runTest("Department: addUser tekrar ID/kullanici adi reddi (sizinti yok)",
            test_department_add_user_duplicates_rejected_without_leak);
    runTest("Department: login gecerli", test_department_login_valid);
    runTest("Department: login gecersiz -> runtime_error", test_department_login_invalid);

    // Department: dersler
    runTest("Department: addCourse kurallari", test_department_add_course_rules);
    runTest("Department: findCourse (const/non-const)", test_department_find_course);
    runTest("Department: findCourseForInstructor erisim kontrolu",
            test_department_find_course_for_instructor);

    // Kural 2
    runTest("Department: enroll gecersiz girdiler", test_department_enroll_invalid_inputs);
    runTest("Kural 2: kredi limiti (sinirda kabul, asimda red)", test_rule2_credit_limit_enforced);
    runTest("Kural 2: drop krediyi serbest birakir", test_rule2_drop_frees_credits_and_allows_reenroll);
    runTest("Kural 2: tek ders limiti asiyor", test_rule2_single_course_exceeding_limit);
    runTest("Kural 2: kredi ogrenci bazinda", test_rule2_credits_are_per_student);
    runTest("Department: kontenjan / tekrar kayit Course'a devredilir",
            test_department_enroll_course_rules_delegated);
    runTest("Department: drop hatalari ve Grading durumu", test_department_drop_errors_and_state);
    runTest("Department: printAllCourses ciktisi", test_department_print_all_courses);

    // Menu
    runTest("Menu: gecerli secim ve gosterim", test_menu_valid_choice_and_display);
    runTest("Menu: gecersiz girdiler reddedilir", test_menu_rejects_invalid_then_accepts);
    runTest("Menu: EOF -> -1", test_menu_eof_returns_minus_one);
    runTest("Menu: Windows satir sonu (\\r\\n)", test_menu_handles_windows_line_endings);
    runTest("Menu: seceneksiz menu hicbir secimi kabul etmez", test_menu_without_options_never_accepts);
    runTest("Menu: readInt", test_menu_read_int);
    runTest("Menu: readInt tasma ve EOF", test_menu_read_int_overflow_and_eof);
    runTest("Menu: readDouble", test_menu_read_double);
    runTest("Menu: readLine", test_menu_read_line);
    runTest("Menu: EOF sonrasi std::cin durumu geri yuklenir", test_io_redirect_restores_cin_state);

    // Menu entegrasyonu
    runTest("Student menusu: kayit ve kredi kurali", test_student_menu_enroll_with_credit_rule);
    runTest("Student menusu: gecersiz girdiler ve birakma", test_student_menu_invalid_inputs_and_drop);
    runTest("Student menusu: girdi ortasinda EOF guvenli", test_student_menu_eof_mid_input_is_safe);
    runTest("Student menusu: olmayan ders", test_student_menu_unknown_course);
    runTest("Instructor menusu: baskasinin dersine erisim reddi",
            test_instructor_menu_cannot_touch_other_course);
    runTest("Instructor menusu: degerlendirme ekleme ve not girisi baslatma",
            test_instructor_menu_add_assessment_and_start_grading);
    runTest("Instructor menusu: gecersiz degerlendirme state'i degistirmez",
            test_instructor_menu_invalid_assessment_does_not_change_state);

    return printSummary();
}
