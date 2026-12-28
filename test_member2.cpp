/*
 * Dosya   : test_member2.cpp
 * Yazar   : Grup Uyesi 2 (Ad Soyad)
 * Tarih   : 26.12.2026
 * Aciklama: Grup Uyesi 2 siniflarinin birim testleri:
 *           CourseStatus, CollectionUtils, Enrollment, Course.
 *           (Student / Instructor / Assessment / GradingPolicy sadece
 *           isbirlikci nesne olarak kullanilir.)
 *
 * Derleme:
 *   g++ -std=c++14 -Wall -Wextra -pedantic -Isrc tests/test_member2.cpp
 *       src/Assessment.cpp src/Exam.cpp src/Homework.cpp src/Project.cpp
 *       src/GradingPolicy.cpp src/LetterGrading.cpp src/PassFailGrading.cpp
 *       src/Enrollment.cpp src/Course.cpp src/User.cpp src/Student.cpp
 *       src/Instructor.cpp src/Department.cpp src/Menu.cpp
 *       -o tests/test_member2.exe
 */

#include "CollectionUtils.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Enrollment.h"

#include "Exam.h"
#include "GradingPolicy.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"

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

// std::cout ciktisini gecici olarak yakalar (RAII: istisnada da geri yukler).
class CoutCapture {
public:
    CoutCapture() : oldBuf(std::cout.rdbuf(buffer.rdbuf())) {}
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

const double NaN = std::numeric_limits<double>::quiet_NaN();
const double INF = std::numeric_limits<double>::infinity();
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

// CollectionUtils testleri icin getID() saglayan basit tip.
class Item {
public:
    explicit Item(int id) : id(id) {}
    int getID() const { return id; }
private:
    int id;
};

// deleteAll testinde yikici cagrilarini sayan tip.
class TrackedItem {
public:
    static int destroyed;
    explicit TrackedItem(int id) : id(id) {}
    ~TrackedItem() { ++destroyed; }
    int getID() const { return id; }
private:
    int id;
};
int TrackedItem::destroyed = 0;

// PDF Sayfa 4 ornegi: Midterm %30, Homework %20 (max 10), Final %50 (min 40).
Course makePdfCourse(Instructor* ins, int capacity = 10) {
    Course c(101, "Nesne Yonelimli Programlama", 4, capacity, ins);
    c.addAssessment(new Exam("Midterm", 30.0));
    c.addAssessment(new Homework("Homework", 20.0, 10.0));
    c.addAssessment(new Exam("Final", 50.0, 40.0));
    return c;
}

} // namespace

// ============================================================================
//                              COURSE STATUS
// ============================================================================

void test_course_status_to_string() {
    CHECK_EQ_STR(courseStatusToString(CourseStatus::Open), "Acik");
    CHECK_EQ_STR(courseStatusToString(CourseStatus::Grading), "Not Girisi");
    CHECK_EQ_STR(courseStatusToString(CourseStatus::Finalized), "Kesinlesti");
}

void test_course_status_unknown_value() {
    // Tanimsiz bir enum degeri icin guvenli varsayilan metin.
    CHECK_EQ_STR(courseStatusToString(static_cast<CourseStatus>(42)), "Bilinmiyor");
}

// ============================================================================
//                             COLLECTION UTILS
// ============================================================================

void test_round_to_two_decimals() {
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(0.0), 0.0, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(100.0), 100.0, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(1.234), 1.23, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(1.235), 1.24, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(84.995), 85.0, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(89.994), 89.99, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(89.996), 90.0, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(67.0), 67.0, EPS);
    CHECK_NEAR(CollectionUtils::roundToTwoDecimals(54.5), 54.5, EPS);
}

void test_find_by_id_non_const() {
    std::vector<Item> items;
    items.push_back(Item(10));
    items.push_back(Item(20));
    items.push_back(Item(30));

    Item* found = CollectionUtils::findByID(items, 20);
    CHECK(found != nullptr);
    CHECK(found == &items[1]);
    CHECK(CollectionUtils::findByID(items, 99) == nullptr);
    CHECK(CollectionUtils::findByID(items, 0) == nullptr);
    CHECK(CollectionUtils::findByID(items, -10) == nullptr);
}

void test_find_by_id_const_and_empty() {
    std::vector<Item> items;
    items.push_back(Item(5));
    items.push_back(Item(5));   // ayni ID: ilk eleman dondurulmeli
    const std::vector<Item>& constItems = items;

    const Item* found = CollectionUtils::findByID(constItems, 5);
    CHECK(found == &items[0]);

    const std::vector<Item> empty;
    CHECK(CollectionUtils::findByID(empty, 5) == nullptr);
}

void test_find_ptr_by_id_skips_null() {
    Item a(1);
    Item b(2);
    std::vector<Item*> ptrs;
    ptrs.push_back(nullptr);
    ptrs.push_back(&a);
    ptrs.push_back(nullptr);
    ptrs.push_back(&b);

    CHECK(CollectionUtils::findPtrByID(ptrs, 1) == &a);
    CHECK(CollectionUtils::findPtrByID(ptrs, 2) == &b);
    CHECK(CollectionUtils::findPtrByID(ptrs, 3) == nullptr);

    std::vector<Item*> empty;
    CHECK(CollectionUtils::findPtrByID(empty, 1) == nullptr);
}

void test_contains_ptr() {
    Item a(1);
    Item b(2);
    Item c(3);
    std::vector<Item*> ptrs;
    ptrs.push_back(&a);
    ptrs.push_back(&b);

    CHECK(CollectionUtils::containsPtr(ptrs, static_cast<const Item*>(&a)));
    CHECK(CollectionUtils::containsPtr(ptrs, static_cast<const Item*>(&b)));
    CHECK(!CollectionUtils::containsPtr(ptrs, static_cast<const Item*>(&c)));
    CHECK(!CollectionUtils::containsPtr(ptrs, static_cast<const Item*>(nullptr)));

    ptrs.push_back(nullptr);
    CHECK(CollectionUtils::containsPtr(ptrs, static_cast<const Item*>(nullptr)));
}

void test_delete_all_destroys_and_clears() {
    TrackedItem::destroyed = 0;
    std::vector<TrackedItem*> items;
    items.push_back(new TrackedItem(1));
    items.push_back(new TrackedItem(2));
    items.push_back(nullptr);            // delete nullptr guvenlidir
    items.push_back(new TrackedItem(3));

    CollectionUtils::deleteAll(items);
    CHECK(TrackedItem::destroyed == 3);
    CHECK(items.empty());

    // Bos vektorde tekrar cagirmak guvenli (idempotent).
    CollectionUtils::deleteAll(items);
    CHECK(TrackedItem::destroyed == 3);
    CHECK(items.empty());
}

// ============================================================================
//                               ENROLLMENT
// ============================================================================

void test_enrollment_construction() {
    Student s(1001, "Ali Veli", "ali", "1234");
    Enrollment e(&s);
    CHECK(e.getStudent() == &s);
    CHECK(e.getStudentID() == 1001);
    CHECK(e.getScores().empty());
    CHECK_NEAR(e.getAverage(), 0.0, EPS);
    CHECK_EQ_STR(e.getLetterGrade(), "");
}

void test_enrollment_null_student_throws() {
    CHECK_THROWS(std::invalid_argument, Enrollment(nullptr));
}

void test_enrollment_reset_and_set_scores() {
    Student s(1001, "Ali Veli", "ali", "1234");
    Enrollment e(&s);

    CHECK_THROWS(std::out_of_range, e.setScore(0, 50.0));   // henuz puan yok

    e.resetScores(3);
    CHECK(e.getScores().size() == 3u);
    for (std::size_t i = 0; i < 3; ++i) {
        CHECK_NEAR(e.getScores()[i], 0.0, EPS);
    }

    e.setScore(0, 70.0);
    e.setScore(2, 55.5);
    CHECK_NEAR(e.getScores()[0], 70.0, EPS);
    CHECK_NEAR(e.getScores()[1], 0.0, EPS);
    CHECK_NEAR(e.getScores()[2], 55.5, EPS);

    e.setScore(0, 80.0);   // guncelleme
    CHECK_NEAR(e.getScores()[0], 80.0, EPS);

    CHECK_THROWS(std::out_of_range, e.setScore(3, 10.0));
    CHECK_NEAR(e.getScores()[2], 55.5, EPS);   // state bozulmadi

    e.resetScores(2);                         // yeniden sifirlama
    CHECK(e.getScores().size() == 2u);
    CHECK_NEAR(e.getScores()[0], 0.0, EPS);

    e.resetScores(0);
    CHECK(e.getScores().empty());
}

void test_enrollment_calculate_average_pdf_example() {
    Student s(1001, "Ali Veli", "ali", "1234");
    Exam midterm("Midterm", 30.0);
    Homework hw("Homework", 20.0, 10.0);
    Exam final_("Final", 50.0, 40.0);
    std::vector<Assessment*> list;
    list.push_back(&midterm);
    list.push_back(&hw);
    list.push_back(&final_);

    Enrollment e(&s);
    e.resetScores(3);
    e.setScore(0, 70.0);
    e.setScore(1, 8.0);
    e.setScore(2, 60.0);
    CHECK_NEAR(e.calculateAverage(list), 67.0, EPS);
    CHECK_NEAR(e.getAverage(), 67.0, EPS);
    CHECK(e.passedAll(list));

    e.setScore(2, 35.0);
    CHECK_NEAR(e.calculateAverage(list), 54.5, EPS);
    CHECK(!e.passedAll(list));
}

void test_enrollment_missing_scores_count_as_zero() {
    Student s(1001, "Ali Veli", "ali", "1234");
    Exam a("A", 50.0);
    Exam b("B", 50.0, 40.0);
    std::vector<Assessment*> list;
    list.push_back(&a);
    list.push_back(&b);

    Enrollment e(&s);   // hic puan yok (resetScores cagrilmadi)
    CHECK_NEAR(e.calculateAverage(list), 0.0, EPS);
    CHECK(!e.passedAll(list));            // B: 0 < 40

    e.resetScores(1);   // sadece 1 puan var, 2. eksik -> 0
    e.setScore(0, 100.0);
    CHECK_NEAR(e.calculateAverage(list), 50.0, EPS);
    CHECK(!e.passedAll(list));

    std::vector<Assessment*> onlyA;
    onlyA.push_back(&a);
    CHECK(e.passedAll(onlyA));

    std::vector<Assessment*> none;
    CHECK_NEAR(e.calculateAverage(none), 0.0, EPS);
    CHECK(e.passedAll(none));
}

void test_enrollment_average_clamped_to_100() {
    Student s(1001, "Ali Veli", "ali", "1234");
    Exam ex("Final", 50.0);
    Project pr("Proje", 50.0, 50.0);
    std::vector<Assessment*> list;
    list.push_back(&ex);
    list.push_back(&pr);

    Enrollment e(&s);
    e.resetScores(2);
    e.setScore(0, 100.0);
    e.setScore(1, 150.0);   // 50 + 75 = 125 -> 100
    CHECK_NEAR(e.calculateAverage(list), 100.0, EPS);
}

void test_enrollment_null_assessment_throws() {
    Student s(1001, "Ali Veli", "ali", "1234");
    Exam ex("Final", 100.0);
    std::vector<Assessment*> list;
    list.push_back(&ex);
    list.push_back(nullptr);

    Enrollment e(&s);
    CHECK_THROWS(std::invalid_argument, e.calculateAverage(list));
    CHECK_THROWS(std::invalid_argument, e.passedAll(list));
}

void test_enrollment_letter_grade_and_copy() {
    Student s(1001, "Ali Veli", "ali", "1234");
    Enrollment e(&s);
    e.setLetterGrade("BA");
    CHECK_EQ_STR(e.getLetterGrade(), "BA");

    e.resetScores(2);
    e.setScore(1, 42.0);
    Enrollment copy(e);
    e.setScore(1, 99.0);
    e.setLetterGrade("AA");
    CHECK_NEAR(copy.getScores()[1], 42.0, EPS);   // kopya bagimsiz
    CHECK_EQ_STR(copy.getLetterGrade(), "BA");
    CHECK(copy.getStudent() == &s);               // ogrenci paylasilir
}

// ============================================================================
//                         COURSE: kurulum / getter
// ============================================================================

void test_course_valid_construction() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c(101, "Veri Yapilari", 4, 30, &ins);
    CHECK(c.getID() == 101);
    CHECK_EQ_STR(c.getName(), "Veri Yapilari");
    CHECK(c.getCredits() == 4);
    CHECK(c.getCapacity() == 30);
    CHECK(c.getStatus() == CourseStatus::Open);
    CHECK(c.getInstructor() == &ins);
    CHECK(c.getAssessments().empty());
    CHECK(c.getEnrollments().empty());
    CHECK(c.getPolicy() != nullptr);
    CHECK_EQ_STR(c.getPolicy()->getName(), "Harf Notu (AA-FF)");
    CHECK_NEAR(c.getTotalWeight(), 0.0, EPS);
    CHECK(!c.isEnrolled(1001));
    CHECK(c.findEnrollment(1001) == nullptr);
}

void test_course_invalid_construction() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    CHECK_THROWS(std::invalid_argument, Course(0, "Ders", 4, 30, &ins));
    CHECK_THROWS(std::invalid_argument, Course(-5, "Ders", 4, 30, &ins));
    CHECK_THROWS(std::invalid_argument, Course(101, "", 4, 30, &ins));
    CHECK_THROWS(std::invalid_argument, Course(101, "Ders", 0, 30, &ins));
    CHECK_THROWS(std::invalid_argument, Course(101, "Ders", -1, 30, &ins));
    CHECK_THROWS(std::invalid_argument, Course(101, "Ders", 4, 0, &ins));
    CHECK_THROWS(std::invalid_argument, Course(101, "Ders", 4, -3, &ins));
    CHECK_THROWS(std::invalid_argument, Course(101, "Ders", 4, 30, nullptr));
}

// ============================================================================
//                 KURAL 1: Kontenjan ve tekrar kayit reddi
// ============================================================================

void test_rule1_capacity_limit() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Student s2(1002, "Veli", "veli", "2");
    Student s3(1003, "Can", "can", "3");
    Course c(101, "Ders", 3, 2, &ins);

    c.enroll(&s1);
    c.enroll(&s2);
    CHECK(c.getEnrollments().size() == 2u);

    CHECK_THROWS(std::runtime_error, c.checkEnrollable(&s3));
    CHECK_THROWS(std::runtime_error, c.enroll(&s3));
    CHECK(c.getEnrollments().size() == 2u);
    CHECK(!c.isEnrolled(1003));

    // Birakma kontenjan acar.
    c.drop(1001);
    CHECK(!c.isEnrolled(1001));
    CHECK_NO_THROW(c.enroll(&s3));
    CHECK(c.isEnrolled(1003));
    CHECK(c.getEnrollments().size() == 2u);
}

void test_rule1_duplicate_enrollment_rejected() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course c(101, "Ders", 3, 5, &ins);

    c.enroll(&s1);
    CHECK_THROWS(std::logic_error, c.checkEnrollable(&s1));
    CHECK_THROWS(std::logic_error, c.enroll(&s1));
    CHECK(c.getEnrollments().size() == 1u);
    CHECK(c.findEnrollment(1001) != nullptr);
    CHECK(c.findEnrollment(1001)->getStudent() == &s1);
}

void test_rule1_duplicate_checked_before_capacity() {
    // Ders doluyken ayni ogrenci tekrar denerse "zaten kayitli" hatasi alir.
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course c(101, "Ders", 3, 1, &ins);
    c.enroll(&s1);
    bool gotLogic = false;
    try {
        c.enroll(&s1);
    } catch (const std::runtime_error&) {
        gotLogic = false;
    } catch (const std::logic_error&) {
        gotLogic = true;
    }
    CHECK(gotLogic);
    CHECK(c.getEnrollments().size() == 1u);
}

void test_enroll_null_and_drop_unknown() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course c(101, "Ders", 3, 5, &ins);
    c.enroll(&s1);

    CHECK_THROWS(std::invalid_argument, c.enroll(nullptr));
    CHECK_THROWS(std::invalid_argument, c.checkEnrollable(nullptr));
    CHECK_THROWS(std::out_of_range, c.drop(9999));
    CHECK(c.getEnrollments().size() == 1u);

    c.drop(1001);
    CHECK_THROWS(std::out_of_range, c.drop(1001));   // ikinci kez birakma
    CHECK(c.getEnrollments().empty());
}

// ============================================================================
//                 KURAL 3: Agirlik toplami ve startGrading
// ============================================================================

void test_rule3_weight_cannot_exceed_100() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c(101, "Ders", 3, 5, &ins);

    c.addAssessment(new Exam("Vize", 60.0));
    CHECK_THROWS(std::logic_error, c.addAssessment(new Exam("Final", 50.0)));
    CHECK_NEAR(c.getTotalWeight(), 60.0, EPS);
    CHECK(c.getAssessments().size() == 1u);

    c.addAssessment(new Exam("Final", 40.0));
    CHECK_NEAR(c.getTotalWeight(), 100.0, EPS);

    CHECK_THROWS(std::logic_error, c.addAssessment(new Homework("Odev", 0.01)));
    CHECK(c.getAssessments().size() == 2u);
    CHECK_NEAR(c.getTotalWeight(), 100.0, EPS);
}

void test_rule3_start_grading_requires_exactly_100() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c(101, "Ders", 3, 5, &ins);

    CHECK_THROWS(std::logic_error, c.startGrading());   // hic degerlendirme yok
    CHECK(c.getStatus() == CourseStatus::Open);

    c.addAssessment(new Exam("Vize", 40.0));
    c.addAssessment(new Homework("Odev", 59.99));
    CHECK_THROWS(std::logic_error, c.startGrading());   // 99.99 < 100
    CHECK(c.getStatus() == CourseStatus::Open);

    c.addAssessment(new Project("Proje", 0.01));
    CHECK_NO_THROW(c.startGrading());                   // 100
    CHECK(c.getStatus() == CourseStatus::Grading);
}

void test_rule3_floating_point_tolerance() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c(101, "Ders", 3, 5, &ins);
    c.addAssessment(new Exam("A", 33.33));
    c.addAssessment(new Exam("B", 33.33));
    c.addAssessment(new Exam("C", 33.34));
    CHECK_NEAR(c.getTotalWeight(), 100.0, 1e-6);
    CHECK_NO_THROW(c.startGrading());
    CHECK(c.getStatus() == CourseStatus::Grading);
}

void test_add_assessment_invalid_inputs() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c(101, "Ders", 3, 5, &ins);

    CHECK_THROWS(std::invalid_argument, c.addAssessment(nullptr));

    Exam* vize = new Exam("Vize", 30.0);
    c.addAssessment(vize);
    // Ayni isaretci tekrar eklenemez (sahiplik alinmaz, cift silme olmaz).
    CHECK_THROWS(std::invalid_argument, c.addAssessment(vize));
    // Ayni isimde ikinci degerlendirme eklenemez.
    CHECK_THROWS(std::invalid_argument, c.addAssessment(new Homework("Vize", 10.0)));

    CHECK(c.getAssessments().size() == 1u);
    CHECK(c.getAssessments()[0] == vize);
    CHECK_NEAR(c.getTotalWeight(), 30.0, EPS);
}

// ============================================================================
//                  KURAL 4: Durum gecisleri (state machine)
// ============================================================================

void test_rule4_open_state_restrictions() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course c = makePdfCourse(&ins);
    c.enroll(&s1);

    // Open: not girisi ve kesinlestirme yapilamaz.
    CHECK_THROWS(std::logic_error, c.enterScore(1001, 0, 50.0));
    CHECK_THROWS(std::logic_error, c.finalizeGrades());
    CHECK(c.getStatus() == CourseStatus::Open);
    CHECK(c.findEnrollment(1001)->getScores().empty());
}

void test_rule4_grading_state_restrictions() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Student s2(1002, "Veli", "veli", "2");
    Course c = makePdfCourse(&ins);
    c.enroll(&s1);
    c.startGrading();
    CHECK(c.getStatus() == CourseStatus::Grading);

    // startGrading her kayit icin degerlendirme sayisi kadar 0 puan olusturur.
    CHECK(c.findEnrollment(1001)->getScores().size() == 3u);

    // Grading: Open'a ozgu islemler yasak.
    CHECK_THROWS(std::logic_error, c.addAssessment(new Exam("Quiz", 1.0)));
    CHECK_THROWS(std::logic_error, c.setPolicy(new PassFailGrading()));
    CHECK_THROWS(std::logic_error, c.enroll(&s2));
    CHECK_THROWS(std::logic_error, c.checkEnrollable(&s2));
    CHECK_THROWS(std::logic_error, c.drop(1001));
    CHECK_THROWS(std::logic_error, c.startGrading());   // tekrar baslatilamaz

    // State degismedi.
    CHECK(c.getStatus() == CourseStatus::Grading);
    CHECK(c.getAssessments().size() == 3u);
    CHECK(c.getEnrollments().size() == 1u);
    CHECK(c.isEnrolled(1001));
    CHECK_EQ_STR(c.getPolicy()->getName(), "Harf Notu (AA-FF)");
}

void test_rule4_enter_score_validation() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course c = makePdfCourse(&ins);
    c.enroll(&s1);
    c.startGrading();

    CHECK_NO_THROW(c.enterScore(1001, 0, 70.0));
    CHECK_THROWS(std::out_of_range, c.enterScore(1001, 3, 50.0));      // index
    CHECK_THROWS(std::out_of_range, c.enterScore(1001, 1, 10.5));      // HW max 10
    CHECK_THROWS(std::out_of_range, c.enterScore(1001, 0, -1.0));
    CHECK_THROWS(std::invalid_argument, c.enterScore(1001, 0, NaN));
    CHECK_THROWS(std::invalid_argument, c.enterScore(1001, 0, INF));
    CHECK_THROWS(std::out_of_range, c.enterScore(9999, 0, 50.0));      // kayitsiz

    const std::vector<double>& sc = c.findEnrollment(1001)->getScores();
    CHECK_NEAR(sc[0], 70.0, EPS);   // hatali girisler state'i bozmadi
    CHECK_NEAR(sc[1], 0.0, EPS);
    CHECK_NEAR(sc[2], 0.0, EPS);

    c.enterScore(1001, 0, 85.0);    // guncelleme
    CHECK_NEAR(c.findEnrollment(1001)->getScores()[0], 85.0, EPS);
}

void test_rule4_finalized_state_is_immutable() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Student s2(1002, "Veli", "veli", "2");
    Course c = makePdfCourse(&ins);
    c.enroll(&s1);
    c.startGrading();
    c.enterScore(1001, 0, 70.0);
    c.enterScore(1001, 1, 8.0);
    c.enterScore(1001, 2, 60.0);
    c.finalizeGrades();
    CHECK(c.getStatus() == CourseStatus::Finalized);

    CHECK_THROWS(std::logic_error, c.addAssessment(new Exam("Quiz", 1.0)));
    CHECK_THROWS(std::logic_error, c.setPolicy(new PassFailGrading()));
    CHECK_THROWS(std::logic_error, c.enroll(&s2));
    CHECK_THROWS(std::logic_error, c.drop(1001));
    CHECK_THROWS(std::logic_error, c.startGrading());
    CHECK_THROWS(std::logic_error, c.enterScore(1001, 0, 100.0));
    CHECK_THROWS(std::logic_error, c.finalizeGrades());

    const Enrollment* e = c.findEnrollment(1001);
    CHECK(e != nullptr);
    CHECK_NEAR(e->getScores()[0], 70.0, EPS);
    CHECK_NEAR(e->getAverage(), 67.0, EPS);
    CHECK_EQ_STR(e->getLetterGrade(), "DC");
    CHECK(c.getStatus() == CourseStatus::Finalized);
}

void test_set_policy_in_open_state() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c(101, "Ders", 3, 5, &ins);
    CHECK_THROWS(std::invalid_argument, c.setPolicy(nullptr));
    CHECK_EQ_STR(c.getPolicy()->getName(), "Harf Notu (AA-FF)");

    c.setPolicy(new PassFailGrading());
    CHECK_EQ_STR(c.getPolicy()->getName(), "Yeterli/Yetersiz (YT/YZ)");
    c.setPolicy(new LetterGrading());
    CHECK_EQ_STR(c.getPolicy()->getName(), "Harf Notu (AA-FF)");
}

// ============================================================================
//             Notlandirma senaryolari (eksik puan, bonus, PDF)
// ============================================================================

void test_missing_score_counts_as_zero_in_course() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Student s2(1002, "Veli", "veli", "2");
    Course c(101, "Ders", 3, 5, &ins);
    c.addAssessment(new Exam("A", 50.0));
    c.addAssessment(new Exam("B", 50.0));
    c.enroll(&s1);
    c.enroll(&s2);
    c.startGrading();
    c.enterScore(1001, 0, 100.0);   // B girilmedi -> 0
    // s2 icin hic puan girilmedi.
    c.finalizeGrades();

    CHECK_NEAR(c.findEnrollment(1001)->getAverage(), 50.0, EPS);
    CHECK_EQ_STR(c.findEnrollment(1001)->getLetterGrade(), "FD");
    CHECK_NEAR(c.findEnrollment(1002)->getAverage(), 0.0, EPS);
    CHECK_EQ_STR(c.findEnrollment(1002)->getLetterGrade(), "FF");
}

void test_project_bonus_average_clamped_to_100() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course c(101, "Ders", 3, 5, &ins);
    c.addAssessment(new Exam("Final", 50.0));
    c.addAssessment(new Project("Proje", 50.0, 50.0));
    c.enroll(&s1);
    c.startGrading();
    c.enterScore(1001, 0, 100.0);
    c.enterScore(1001, 1, 150.0);   // 50 + 75 = 125 -> 100.00
    CHECK_THROWS(std::out_of_range, c.enterScore(1001, 1, 150.01));
    c.finalizeGrades();

    CHECK_NEAR(c.findEnrollment(1001)->getAverage(), 100.0, EPS);
    CHECK_EQ_STR(c.findEnrollment(1001)->getLetterGrade(), "AA");
}

void test_pdf_page4_example() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali Veli", "ali", "1");
    Student s2(1002, "Ayse Can", "aysec", "2");
    Course c = makePdfCourse(&ins);
    c.enroll(&s1);
    c.enroll(&s2);
    c.startGrading();

    // Ogrenci 1: 70 / 8 / 60 -> 21 + 16 + 30 = 67.00 -> DC
    c.enterScore(1001, 0, 70.0);
    c.enterScore(1001, 1, 8.0);
    c.enterScore(1001, 2, 60.0);
    // Ogrenci 2: 70 / 8 / 35 -> 21 + 16 + 17.5 = 54.50; Final < 40 -> FF
    c.enterScore(1002, 0, 70.0);
    c.enterScore(1002, 1, 8.0);
    c.enterScore(1002, 2, 35.0);
    c.finalizeGrades();

    const Enrollment* e1 = c.findEnrollment(1001);
    const Enrollment* e2 = c.findEnrollment(1002);
    CHECK_NEAR(e1->getAverage(), 67.0, EPS);
    CHECK_EQ_STR(e1->getLetterGrade(), "DC");
    CHECK_NEAR(e2->getAverage(), 54.5, EPS);
    CHECK_EQ_STR(e2->getLetterGrade(), "FF");

    // Yazdirma: ciktida ortalama ve harf notlari yer almali.
    std::string out;
    {
        CoutCapture cap;
        c.printGradeList();
        out = cap.str();
    }
    CHECK(contains(out, "67.00"));
    CHECK(contains(out, "DC"));
    CHECK(contains(out, "54.50"));
    CHECK(contains(out, "FF"));
    CHECK(contains(out, "Kesinlesti"));
}

void test_pass_fail_policy_in_course() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Student s2(1002, "Veli", "veli", "2");
    Course c = makePdfCourse(&ins);
    c.setPolicy(new PassFailGrading());
    c.enroll(&s1);
    c.enroll(&s2);
    c.startGrading();
    c.enterScore(1001, 0, 70.0);
    c.enterScore(1001, 1, 8.0);
    c.enterScore(1001, 2, 60.0);   // 67 -> YT
    c.enterScore(1002, 0, 100.0);
    c.enterScore(1002, 1, 10.0);
    c.enterScore(1002, 2, 39.0);   // 69.5 ama Final < 40 -> YZ
    c.finalizeGrades();
    CHECK_EQ_STR(c.findEnrollment(1001)->getLetterGrade(), "YT");
    CHECK_EQ_STR(c.findEnrollment(1002)->getLetterGrade(), "YZ");
}

void test_print_properties_output() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c = makePdfCourse(&ins);
    std::string out;
    {
        CoutCapture cap;
        c.printProperties();
        c.printGradeList();   // kayitsiz ders
        out = cap.str();
    }
    CHECK(contains(out, "Nesne Yonelimli Programlama"));
    CHECK(contains(out, "Dr. Ayse Kaya"));
    CHECK(contains(out, "Midterm [Exam]"));
    CHECK(contains(out, "Homework [Homework]"));
    CHECK(contains(out, "%100.00"));
    CHECK(contains(out, "(Kayitli ogrenci yok)"));
}

// ============================================================================
//                     RULE OF FIVE: kopyalama ve tasima
// ============================================================================

void test_copy_constructor_is_deep() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Student s2(1002, "Veli", "veli", "2");
    Course original(101, "Ders", 3, 5, &ins);
    original.addAssessment(new Exam("Vize", 40.0));
    original.setPolicy(new PassFailGrading());
    original.enroll(&s1);

    Course copy(original);
    CHECK(copy.getID() == 101);
    CHECK_EQ_STR(copy.getName(), "Ders");
    CHECK(copy.getInstructor() == &ins);   // sahiplik yok: paylasilir
    CHECK(copy.getAssessments().size() == 1u);
    CHECK(copy.getAssessments()[0] != original.getAssessments()[0]);  // derin
    CHECK(copy.getPolicy() != original.getPolicy());                  // derin
    CHECK_EQ_STR(copy.getPolicy()->getName(), "Yeterli/Yetersiz (YT/YZ)");
    CHECK(copy.isEnrolled(1001));

    // Orijinali degistirmek kopyayi ETKILEMEZ.
    original.addAssessment(new Homework("Odev", 60.0));
    original.setPolicy(new LetterGrading());
    original.enroll(&s2);
    original.drop(1001);

    CHECK(copy.getAssessments().size() == 1u);
    CHECK_NEAR(copy.getTotalWeight(), 40.0, EPS);
    CHECK_EQ_STR(copy.getPolicy()->getName(), "Yeterli/Yetersiz (YT/YZ)");
    CHECK(copy.isEnrolled(1001));
    CHECK(!copy.isEnrolled(1002));

    // Kopyayi degistirmek de orijinali etkilemez; durumlar bagimsiz.
    copy.addAssessment(new Exam("Final", 60.0));
    copy.startGrading();
    CHECK(copy.getStatus() == CourseStatus::Grading);
    CHECK(original.getStatus() == CourseStatus::Open);
    CHECK(original.getAssessments().size() == 2u);
}

void test_copy_assignment_is_deep() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Instructor ins2(2, "Mehmet Oz", "mehmet", "pw", "Prof. Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course source = makePdfCourse(&ins);
    source.enroll(&s1);

    Course target(202, "Baska Ders", 2, 3, &ins2);
    target.addAssessment(new Exam("Eski", 100.0));

    target = source;
    CHECK(target.getID() == 101);
    CHECK(target.getInstructor() == &ins);
    CHECK(target.getAssessments().size() == 3u);
    CHECK_EQ_STR(target.getAssessments()[0]->getName(), "Midterm");
    for (std::size_t i = 0; i < 3; ++i) {
        CHECK(target.getAssessments()[i] != source.getAssessments()[i]);
        CHECK_EQ_STR(target.getAssessments()[i]->getType(),
                     source.getAssessments()[i]->getType());
    }
    CHECK(target.getPolicy() != source.getPolicy());

    source.drop(1001);
    source.setPolicy(new PassFailGrading());
    CHECK(target.isEnrolled(1001));
    CHECK_EQ_STR(target.getPolicy()->getName(), "Harf Notu (AA-FF)");
}

void test_copy_self_assignment_safe() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course c = makePdfCourse(&ins);
    c.enroll(&s1);

    Course& alias = c;
    c = alias;   // kopya ile kendine atama

    CHECK(c.getID() == 101);
    CHECK(c.getAssessments().size() == 3u);
    CHECK_EQ_STR(c.getAssessments()[2]->getName(), "Final");
    CHECK_NEAR(c.getTotalWeight(), 100.0, EPS);
    CHECK(c.getPolicy() != nullptr);
    CHECK(c.isEnrolled(1001));
}

void test_move_constructor() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Student s1(1001, "Ali", "ali", "1");
    Course* source = new Course(makePdfCourse(&ins));
    source->enroll(&s1);
    const Assessment* firstPtr = source->getAssessments()[0];
    const GradingPolicy* policyPtr = source->getPolicy();

    Course moved(std::move(*source));
    CHECK(moved.getAssessments().size() == 3u);
    CHECK(moved.getAssessments()[0] == firstPtr);   // kaynaklar devralindi
    CHECK(moved.getPolicy() == policyPtr);
    CHECK(moved.isEnrolled(1001));

    // Kaynak bos ve guvenle yikilabilir (double-free yok).
    CHECK(source->getAssessments().empty());
    CHECK(source->getPolicy() == nullptr);
    CHECK_NEAR(source->getTotalWeight(), 0.0, EPS);
    delete source;

    // Tasinan nesne kullanilmaya devam eder.
    moved.startGrading();
    CHECK(moved.getStatus() == CourseStatus::Grading);
}

void test_move_assignment() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Instructor ins2(2, "Mehmet Oz", "mehmet", "pw", "Prof. Dr.");
    Course source = makePdfCourse(&ins);
    const Assessment* firstPtr = source.getAssessments()[0];

    Course target(202, "Baska Ders", 2, 3, &ins2);
    target.addAssessment(new Exam("Eski", 50.0));
    target = std::move(source);

    CHECK(target.getID() == 101);
    CHECK(target.getInstructor() == &ins);
    CHECK(target.getAssessments().size() == 3u);
    CHECK(target.getAssessments()[0] == firstPtr);
    CHECK(source.getAssessments().empty());
    CHECK(source.getPolicy() == nullptr);

    // Tasinmis-kaynak nesneye yeniden deger atanabilir.
    source = Course(303, "Yeni", 1, 1, &ins2);
    CHECK(source.getID() == 303);
    CHECK(source.getPolicy() != nullptr);

    // Tasinmis nesne yazdirilsa bile cokmez (policy == nullptr).
    Course drained(std::move(source));
    std::string out;
    {
        CoutCapture cap;
        source.printProperties();
        out = cap.str();
    }
    CHECK(contains(out, "(yok)"));
}

void test_move_self_assignment_safe() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course c = makePdfCourse(&ins);
    Course& alias = c;
    c = std::move(alias);
    CHECK(c.getAssessments().size() == 3u);
    CHECK(c.getPolicy() != nullptr);
    CHECK_NEAR(c.getTotalWeight(), 100.0, EPS);
}

void test_swap() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    Course a(101, "A", 3, 5, &ins);
    Course b(202, "B", 4, 6, &ins);
    a.addAssessment(new Exam("X", 10.0));
    a.swap(b);
    CHECK(a.getID() == 202);
    CHECK(a.getAssessments().empty());
    CHECK(b.getID() == 101);
    CHECK(b.getAssessments().size() == 1u);
}

void test_vector_of_courses_reallocation() {
    Instructor ins(1, "Ayse Kaya", "ayse", "pw", "Dr.");
    std::vector<Course> courses;
    for (int i = 1; i <= 20; ++i) {
        Course c(i, "Ders", 3, 5, &ins);
        c.addAssessment(new Exam("Final", 100.0));
        courses.push_back(c);   // kopya + yeniden boyutlandirmada tasima
    }
    CHECK(courses.size() == 20u);
    for (std::size_t i = 0; i < courses.size(); ++i) {
        CHECK(courses[i].getID() == static_cast<int>(i) + 1);
        CHECK(courses[i].getAssessments().size() == 1u);
        CHECK(courses[i].getPolicy() != nullptr);
    }
    courses.erase(courses.begin() + 5);   // ortadan silme: move-assign zinciri
    CHECK(courses.size() == 19u);
    CHECK(courses[5].getID() == 7);
    CHECK(courses[5].getAssessments().size() == 1u);
}

// ============================================================================
//                                  MAIN
// ============================================================================

int main() {
    std::cout << "===== Grup Uyesi 2 Birim Testleri =====\n\n";

    // CourseStatus
    runTest("CourseStatus: metne cevirme", test_course_status_to_string);
    runTest("CourseStatus: tanimsiz deger -> Bilinmiyor", test_course_status_unknown_value);

    // CollectionUtils
    runTest("CollectionUtils: roundToTwoDecimals", test_round_to_two_decimals);
    runTest("CollectionUtils: findByID (non-const)", test_find_by_id_non_const);
    runTest("CollectionUtils: findByID (const, bos, tekrar ID)", test_find_by_id_const_and_empty);
    runTest("CollectionUtils: findPtrByID nullptr atlar", test_find_ptr_by_id_skips_null);
    runTest("CollectionUtils: containsPtr", test_contains_ptr);
    runTest("CollectionUtils: deleteAll siler ve bosaltir", test_delete_all_destroys_and_clears);

    // Enrollment
    runTest("Enrollment: kurulum", test_enrollment_construction);
    runTest("Enrollment: nullptr ogrenci -> invalid_argument", test_enrollment_null_student_throws);
    runTest("Enrollment: resetScores / setScore / guncelleme", test_enrollment_reset_and_set_scores);
    runTest("Enrollment: PDF ornegi ortalama hesabi", test_enrollment_calculate_average_pdf_example);
    runTest("Enrollment: eksik puan 0 sayilir", test_enrollment_missing_scores_count_as_zero);
    runTest("Enrollment: ortalama 100'e sabitlenir", test_enrollment_average_clamped_to_100);
    runTest("Enrollment: nullptr degerlendirme -> invalid_argument", test_enrollment_null_assessment_throws);
    runTest("Enrollment: harf notu ve kopya bagimsizligi", test_enrollment_letter_grade_and_copy);

    // Course temel
    runTest("Course: gecerli kurulum", test_course_valid_construction);
    runTest("Course: gecersiz kurucu argumanlari", test_course_invalid_construction);

    // Kural 1
    runTest("Kural 1: kontenjan siniri", test_rule1_capacity_limit);
    runTest("Kural 1: tekrar kayit reddi", test_rule1_duplicate_enrollment_rejected);
    runTest("Kural 1: tekrar kayit kontrolu kontenjandan once", test_rule1_duplicate_checked_before_capacity);
    runTest("Course: nullptr kayit ve kayitsiz birakma", test_enroll_null_and_drop_unknown);

    // Kural 3
    runTest("Kural 3: agirlik toplami 100'u gecemez", test_rule3_weight_cannot_exceed_100);
    runTest("Kural 3: startGrading tam 100 gerektirir", test_rule3_start_grading_requires_exactly_100);
    runTest("Kural 3: kayan nokta toleransi (33.33+33.33+33.34)", test_rule3_floating_point_tolerance);
    runTest("Course: gecersiz addAssessment girdileri", test_add_assessment_invalid_inputs);

    // Kural 4
    runTest("Kural 4: Open durumunda enterScore/finalize yasak", test_rule4_open_state_restrictions);
    runTest("Kural 4: Grading durumunda add/policy/enroll/drop yasak", test_rule4_grading_state_restrictions);
    runTest("Kural 4: enterScore dogrulamalari", test_rule4_enter_score_validation);
    runTest("Kural 4: Finalized durumunda degisiklik yasak", test_rule4_finalized_state_is_immutable);
    runTest("Course: setPolicy (Open)", test_set_policy_in_open_state);

    // Notlandirma senaryolari
    runTest("Notlandirma: eksik puan 0.0 sayilir", test_missing_score_counts_as_zero_in_course);
    runTest("Notlandirma: Project bonus ile ortalama 100.00'a sabitlenir", test_project_bonus_average_clamped_to_100);
    runTest("Notlandirma: PDF Sayfa 4 ornegi (67.00 DC / 54.50 FF)", test_pdf_page4_example);
    runTest("Notlandirma: PassFail politikasi", test_pass_fail_policy_in_course);
    runTest("Course: printProperties / printGradeList ciktisi", test_print_properties_output);

    // Rule of Five
    runTest("Rule of Five: kopya kurucu derin kopya", test_copy_constructor_is_deep);
    runTest("Rule of Five: kopya atama derin kopya", test_copy_assignment_is_deep);
    runTest("Rule of Five: kopya self-assignment guvenli", test_copy_self_assignment_safe);
    runTest("Rule of Five: tasima kurucu", test_move_constructor);
    runTest("Rule of Five: tasima atama", test_move_assignment);
    runTest("Rule of Five: tasima self-assignment guvenli", test_move_self_assignment_safe);
    runTest("Rule of Five: swap", test_swap);
    runTest("Rule of Five: vector<Course> yeniden boyutlandirma", test_vector_of_courses_reallocation);

    return printSummary();
}
