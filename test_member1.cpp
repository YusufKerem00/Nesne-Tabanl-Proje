/*
 * Dosya   : test_member1.cpp
 * Yazar   : Grup Uyesi 1 (Ad Soyad)
 * Tarih   : 26.12.2026
 * Aciklama: Grup Uyesi 1 siniflarinin birim testleri:
 *           Assessment, Exam, Homework, Project, GradingPolicy,
 *           LetterGrading, PassFailGrading.
 *
 * Derleme (standalone, sadece Grup Uyesi 1 kaynaklari):
 *   g++ -std=c++14 -Wall -Wextra -pedantic -Isrc tests/test_member1.cpp
 *       src/Assessment.cpp src/Exam.cpp src/Homework.cpp src/Project.cpp
 *       src/GradingPolicy.cpp src/LetterGrading.cpp src/PassFailGrading.cpp
 *       -o tests/test_member1.exe
 */

#include "Assessment.h"
#include "Exam.h"
#include "GradingPolicy.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"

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

// Bir dogrulama basarisiz oldugunda firlatilan ozel istisna.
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

// Basit sahiplik yardimcisi (<memory> kullanmadan RAII).
template <typename T>
class ScopedPtr {
public:
    explicit ScopedPtr(T* p) : ptr(p) {}
    ~ScopedPtr() { delete ptr; }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
private:
    ScopedPtr(const ScopedPtr&);
    ScopedPtr& operator=(const ScopedPtr&);
    T* ptr;
};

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

// Ifadenin TAM OLARAK ExType (veya ondan turemis) istisna firlatmasini bekler.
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
//                                 EXAM
// ============================================================================

void test_exam_valid_construction_and_getters() {
    Exam e("Vize", 30.0, 40.0);
    CHECK_EQ_STR(e.getName(), "Vize");
    CHECK_NEAR(e.getWeight(), 30.0, EPS);
    CHECK_NEAR(e.getMinScore(), 40.0, EPS);
    CHECK_NEAR(e.getMaxScore(), 100.0, EPS);
    CHECK_EQ_STR(e.getType(), "Exam");
}

void test_exam_default_min_score_is_zero() {
    Exam e("Quiz", 10.0);
    CHECK_NEAR(e.getMinScore(), 0.0, EPS);
    CHECK(e.isPassing(0.0));
}

void test_exam_weight_boundaries_accepted() {
    CHECK_NO_THROW(Exam("A", 100.0));
    CHECK_NO_THROW(Exam("B", 0.0001));
    CHECK_NO_THROW(Exam("C", 50.0, 0.0));
    CHECK_NO_THROW(Exam("D", 50.0, 100.0));
}

void test_exam_invalid_constructor_arguments() {
    CHECK_THROWS(std::invalid_argument, Exam("", 30.0));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", 0.0));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", -5.0));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", 100.0001));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", NaN));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", INF));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", -INF));
    // minScore sinirlari: [0, 100] (maxScore = 100)
    CHECK_THROWS(std::invalid_argument, Exam("Vize", 30.0, -0.01));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", 30.0, 100.01));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", 30.0, NaN));
    CHECK_THROWS(std::invalid_argument, Exam("Vize", 30.0, INF));
}

void test_exam_validate_score_boundaries() {
    Exam e("Final", 50.0);
    CHECK_NO_THROW(e.validateScore(0.0));
    CHECK_NO_THROW(e.validateScore(-0.0));   // -0.0 == 0.0
    CHECK_NO_THROW(e.validateScore(100.0));
    CHECK_NO_THROW(e.validateScore(55.55));
    CHECK_THROWS(std::out_of_range, e.validateScore(100.0001));
    CHECK_THROWS(std::out_of_range, e.validateScore(-0.0001));
    CHECK_THROWS(std::out_of_range, e.validateScore(std::numeric_limits<double>::max()));
    CHECK_THROWS(std::out_of_range, e.validateScore(-std::numeric_limits<double>::max()));
    CHECK_THROWS(std::invalid_argument, e.validateScore(NaN));
    CHECK_THROWS(std::invalid_argument, e.validateScore(INF));
    CHECK_THROWS(std::invalid_argument, e.validateScore(-INF));
}

void test_exam_contribution() {
    Exam e("Vize", 30.0);
    CHECK_NEAR(e.contribution(70.0), 21.0, EPS);
    CHECK_NEAR(e.contribution(0.0), 0.0, EPS);
    CHECK_NEAR(e.contribution(100.0), 30.0, EPS);
    CHECK_THROWS(std::out_of_range, e.contribution(101.0));
    CHECK_THROWS(std::out_of_range, e.contribution(-1.0));
    CHECK_THROWS(std::invalid_argument, e.contribution(NaN));
}

void test_exam_is_passing_uses_min_score() {
    Exam e("Final", 50.0, 40.0);
    CHECK(e.isPassing(40.0));        // tam sinir gecer
    CHECK(e.isPassing(100.0));
    CHECK(!e.isPassing(39.99));
    CHECK(!e.isPassing(0.0));
    CHECK_THROWS(std::out_of_range, e.isPassing(100.5));
    CHECK_THROWS(std::invalid_argument, e.isPassing(NaN));
}

void test_exam_clone_is_deep_and_preserves_type() {
    Exam original("Final", 50.0, 40.0);
    ScopedPtr<Exam> copy(original.clone());
    CHECK(copy.get() != nullptr);
    CHECK(copy.get() != &original);
    CHECK_EQ_STR(copy->getName(), "Final");
    CHECK_NEAR(copy->getWeight(), 50.0, EPS);
    CHECK_NEAR(copy->getMinScore(), 40.0, EPS);
    CHECK_EQ_STR(copy->getType(), "Exam");
    CHECK(!copy->isPassing(39.0));
}

// ============================================================================
//                               HOMEWORK
// ============================================================================

void test_homework_valid_construction_and_getters() {
    Homework h("Odev 1", 20.0, 10.0);
    CHECK_EQ_STR(h.getName(), "Odev 1");
    CHECK_NEAR(h.getWeight(), 20.0, EPS);
    CHECK_NEAR(h.getMaxScore(), 10.0, EPS);
    CHECK_EQ_STR(h.getType(), "Homework");
}

void test_homework_default_max_score_is_100() {
    Homework h("Odev", 10.0);
    CHECK_NEAR(h.getMaxScore(), 100.0, EPS);
}

void test_homework_invalid_constructor_arguments() {
    CHECK_THROWS(std::invalid_argument, Homework("", 20.0, 10.0));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", 0.0, 10.0));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", -1.0, 10.0));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", 101.0, 10.0));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", NaN, 10.0));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", 20.0, 0.0));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", 20.0, -10.0));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", 20.0, NaN));
    CHECK_THROWS(std::invalid_argument, Homework("Odev", 20.0, INF));
    CHECK_NO_THROW(Homework("Odev", 20.0, 0.5));   // kucuk ama pozitif
}

void test_homework_validate_score_boundaries() {
    Homework h("Odev", 20.0, 10.0);
    CHECK_NO_THROW(h.validateScore(0.0));
    CHECK_NO_THROW(h.validateScore(10.0));
    CHECK_THROWS(std::out_of_range, h.validateScore(10.01));
    CHECK_THROWS(std::out_of_range, h.validateScore(100.0));   // max 10!
    CHECK_THROWS(std::out_of_range, h.validateScore(-0.01));
    CHECK_THROWS(std::invalid_argument, h.validateScore(NaN));
    CHECK_THROWS(std::invalid_argument, h.validateScore(INF));
    CHECK_THROWS(std::invalid_argument, h.validateScore(-INF));
}

void test_homework_contribution_scales_by_max_score() {
    Homework h("Odev", 20.0, 10.0);
    CHECK_NEAR(h.contribution(8.0), 16.0, EPS);
    CHECK_NEAR(h.contribution(10.0), 20.0, EPS);
    CHECK_NEAR(h.contribution(0.0), 0.0, EPS);
    CHECK_THROWS(std::out_of_range, h.contribution(11.0));
}

void test_homework_is_passing_default_always_true_for_valid() {
    Homework h("Odev", 20.0, 10.0);
    CHECK(h.isPassing(0.0));
    CHECK(h.isPassing(10.0));
    CHECK_THROWS(std::out_of_range, h.isPassing(10.5));
    CHECK_THROWS(std::invalid_argument, h.isPassing(NaN));
}

void test_homework_clone() {
    Homework original("Odev", 20.0, 10.0);
    ScopedPtr<Homework> copy(original.clone());
    CHECK(copy.get() != &original);
    CHECK_NEAR(copy->getMaxScore(), 10.0, EPS);
    CHECK_NEAR(copy->contribution(8.0), 16.0, EPS);
    CHECK_EQ_STR(copy->getType(), "Homework");
}

// ============================================================================
//                                PROJECT
// ============================================================================

void test_project_valid_construction_and_getters() {
    Project p("Proje", 40.0, 20.0);
    CHECK_EQ_STR(p.getName(), "Proje");
    CHECK_NEAR(p.getWeight(), 40.0, EPS);
    CHECK_NEAR(p.getBonusLimit(), 20.0, EPS);
    CHECK_NEAR(p.getMaxScore(), 120.0, EPS);
    CHECK_EQ_STR(p.getType(), "Project");
}

void test_project_default_bonus_is_zero() {
    Project p("Proje", 40.0);
    CHECK_NEAR(p.getBonusLimit(), 0.0, EPS);
    CHECK_NEAR(p.getMaxScore(), 100.0, EPS);
    CHECK_THROWS(std::out_of_range, p.validateScore(100.01));
}

void test_project_invalid_constructor_arguments() {
    CHECK_THROWS(std::invalid_argument, Project("", 40.0, 10.0));
    CHECK_THROWS(std::invalid_argument, Project("Proje", 0.0, 10.0));
    CHECK_THROWS(std::invalid_argument, Project("Proje", 100.5, 10.0));
    CHECK_THROWS(std::invalid_argument, Project("Proje", INF, 10.0));
    CHECK_THROWS(std::invalid_argument, Project("Proje", 40.0, -0.01));
    CHECK_THROWS(std::invalid_argument, Project("Proje", 40.0, -10.0));
    CHECK_THROWS(std::invalid_argument, Project("Proje", 40.0, NaN));
    CHECK_THROWS(std::invalid_argument, Project("Proje", 40.0, INF));
}

void test_project_validate_score_with_bonus() {
    Project p("Proje", 40.0, 20.0);
    CHECK_NO_THROW(p.validateScore(0.0));
    CHECK_NO_THROW(p.validateScore(100.0));
    CHECK_NO_THROW(p.validateScore(110.0));
    CHECK_NO_THROW(p.validateScore(120.0));               // 100 + bonusLimit
    CHECK_THROWS(std::out_of_range, p.validateScore(120.01));
    CHECK_THROWS(std::out_of_range, p.validateScore(-0.01));
    CHECK_THROWS(std::invalid_argument, p.validateScore(NaN));
    CHECK_THROWS(std::invalid_argument, p.validateScore(INF));
    CHECK_THROWS(std::invalid_argument, p.validateScore(-INF));
}

void test_project_contribution_allows_bonus_over_weight() {
    Project p("Proje", 40.0, 20.0);
    CHECK_NEAR(p.contribution(100.0), 40.0, EPS);
    CHECK_NEAR(p.contribution(120.0), 48.0, EPS);  // bonus: agirliktan fazla
    CHECK_NEAR(p.contribution(50.0), 20.0, EPS);
    CHECK_THROWS(std::out_of_range, p.contribution(121.0));
}

void test_project_is_passing_and_clone() {
    Project original("Proje", 40.0, 15.0);
    CHECK(original.isPassing(0.0));
    CHECK(original.isPassing(115.0));
    CHECK_THROWS(std::out_of_range, original.isPassing(115.5));

    ScopedPtr<Project> copy(original.clone());
    CHECK(copy.get() != &original);
    CHECK_NEAR(copy->getBonusLimit(), 15.0, EPS);
    CHECK_NEAR(copy->getMaxScore(), 115.0, EPS);
    CHECK_EQ_STR(copy->getType(), "Project");
}

// ============================================================================
//                   POLIMORFIZM / LISKOV (Assessment*)
// ============================================================================

void test_assessment_polymorphism_through_base_pointer() {
    std::vector<Assessment*> list;
    list.push_back(new Exam("Vize", 30.0, 40.0));
    list.push_back(new Homework("Odev", 20.0, 10.0));
    list.push_back(new Project("Proje", 50.0, 10.0));

    struct Cleanup {
        std::vector<Assessment*>& v;
        explicit Cleanup(std::vector<Assessment*>& x) : v(x) {}
        ~Cleanup() {
            for (std::size_t i = 0; i < v.size(); ++i) delete v[i];
        }
    } cleanup(list);

    CHECK_EQ_STR(list[0]->getType(), "Exam");
    CHECK_EQ_STR(list[1]->getType(), "Homework");
    CHECK_EQ_STR(list[2]->getType(), "Project");

    CHECK_NEAR(list[0]->getMaxScore(), 100.0, EPS);
    CHECK_NEAR(list[1]->getMaxScore(), 10.0, EPS);
    CHECK_NEAR(list[2]->getMaxScore(), 110.0, EPS);

    // Sanal isPassing: Exam kendi kuralini, digerleri varsayilani kullanir.
    CHECK(!list[0]->isPassing(39.0));
    CHECK(list[1]->isPassing(0.0));
    CHECK(list[2]->isPassing(0.0));

    // Template Method: ust sinir her alt sinifin getMaxScore() degeri.
    CHECK_THROWS(std::out_of_range, list[0]->validateScore(100.5));
    CHECK_THROWS(std::out_of_range, list[1]->validateScore(10.5));
    CHECK_NO_THROW(list[2]->validateScore(110.0));

    // Tum turler ayni gecersiz sayi sozlesmesine uyar.
    for (std::size_t i = 0; i < list.size(); ++i) {
        CHECK_THROWS(std::invalid_argument, list[i]->validateScore(NaN));
        CHECK_THROWS(std::out_of_range, list[i]->validateScore(-1.0));
        CHECK_NO_THROW(list[i]->validateScore(0.0));
    }
}

void test_assessment_clone_via_base_preserves_dynamic_type() {
    Exam exam("Final", 50.0, 40.0);
    Homework hw("Odev", 20.0, 10.0);
    Project proj("Proje", 30.0, 5.0);
    const Assessment* originals[3] = { &exam, &hw, &proj };

    for (int i = 0; i < 3; ++i) {
        ScopedPtr<Assessment> c(originals[i]->clone());
        CHECK(c.get() != originals[i]);
        CHECK_EQ_STR(c->getType(), originals[i]->getType());
        CHECK_EQ_STR(c->getName(), originals[i]->getName());
        CHECK_NEAR(c->getWeight(), originals[i]->getWeight(), EPS);
        CHECK_NEAR(c->getMaxScore(), originals[i]->getMaxScore(), EPS);
    }
    ScopedPtr<Assessment> e(exam.clone());
    CHECK(dynamic_cast<Exam*>(e.get()) != nullptr);
    ScopedPtr<Assessment> h(hw.clone());
    CHECK(dynamic_cast<Homework*>(h.get()) != nullptr);
    ScopedPtr<Assessment> p(proj.clone());
    CHECK(dynamic_cast<Project*>(p.get()) != nullptr);
}

// ============================================================================
//                            LETTER GRADING
// ============================================================================

void test_letter_grading_all_ranges() {
    LetterGrading g;
    CHECK_EQ_STR(g.letterFor(100.0, true), "AA");
    CHECK_EQ_STR(g.letterFor(90.0, true), "AA");
    CHECK_EQ_STR(g.letterFor(89.99, true), "BA");
    CHECK_EQ_STR(g.letterFor(85.0, true), "BA");
    CHECK_EQ_STR(g.letterFor(84.99, true), "BB");
    CHECK_EQ_STR(g.letterFor(80.0, true), "BB");
    CHECK_EQ_STR(g.letterFor(79.99, true), "CB");
    CHECK_EQ_STR(g.letterFor(75.0, true), "CB");
    CHECK_EQ_STR(g.letterFor(74.99, true), "CC");
    CHECK_EQ_STR(g.letterFor(70.0, true), "CC");
    CHECK_EQ_STR(g.letterFor(69.99, true), "DC");
    CHECK_EQ_STR(g.letterFor(65.0, true), "DC");
    CHECK_EQ_STR(g.letterFor(64.99, true), "DD");
    CHECK_EQ_STR(g.letterFor(60.0, true), "DD");
    CHECK_EQ_STR(g.letterFor(59.99, true), "FD");
    CHECK_EQ_STR(g.letterFor(50.0, true), "FD");
    CHECK_EQ_STR(g.letterFor(49.99, true), "FF");
    CHECK_EQ_STR(g.letterFor(0.0, true), "FF");
}

void test_letter_grading_rounding_boundaries() {
    LetterGrading g;
    CHECK_EQ_STR(g.letterFor(89.994, true), "BA");   // -> 89.99
    CHECK_EQ_STR(g.letterFor(89.995, true), "AA");   // -> 90.00 (yarim yukari)
    CHECK_EQ_STR(g.letterFor(89.996, true), "AA");   // -> 90.00
    CHECK_EQ_STR(g.letterFor(84.995, true), "BA");   // -> 85.00
    CHECK_EQ_STR(g.letterFor(84.994, true), "BB");
    CHECK_EQ_STR(g.letterFor(49.995, true), "FD");   // -> 50.00
    CHECK_EQ_STR(g.letterFor(49.994, true), "FF");
}

void test_letter_grading_clamps_over_100() {
    LetterGrading g;
    CHECK_EQ_STR(g.letterFor(100.0001, true), "AA");
    CHECK_EQ_STR(g.letterFor(150.0, true), "AA");
    CHECK_EQ_STR(g.letterFor(std::numeric_limits<double>::max(), true), "AA");
}

void test_letter_grading_invalid_average_throws() {
    LetterGrading g;
    CHECK_THROWS(std::invalid_argument, g.letterFor(-0.01, true));
    CHECK_THROWS(std::invalid_argument, g.letterFor(-100.0, true));
    CHECK_THROWS(std::invalid_argument, g.letterFor(NaN, true));
    CHECK_THROWS(std::invalid_argument, g.letterFor(INF, true));
    CHECK_THROWS(std::invalid_argument, g.letterFor(-INF, true));
    // Gecersiz ortalama, passed == false olsa bile hata verir.
    CHECK_THROWS(std::invalid_argument, g.letterFor(-1.0, false));
    CHECK_THROWS(std::invalid_argument, g.letterFor(NaN, false));
    CHECK_NO_THROW(g.letterFor(-0.0, true));          // -0.0 negatif sayilmaz
}

void test_letter_grading_not_passed_is_always_ff() {
    LetterGrading g;
    CHECK_EQ_STR(g.letterFor(95.0, false), "FF");
    CHECK_EQ_STR(g.letterFor(100.0, false), "FF");
    CHECK_EQ_STR(g.letterFor(150.0, false), "FF");
    CHECK_EQ_STR(g.letterFor(67.0, false), "FF");
    CHECK_EQ_STR(g.letterFor(0.0, false), "FF");
}

void test_letter_grading_name_and_clone() {
    LetterGrading g;
    CHECK_EQ_STR(g.getName(), "Harf Notu (AA-FF)");
    ScopedPtr<LetterGrading> c(g.clone());
    CHECK(c.get() != &g);
    CHECK_EQ_STR(c->getName(), g.getName());
    CHECK_EQ_STR(c->letterFor(89.996, true), "AA");
}

// ============================================================================
//                           PASS/FAIL GRADING
// ============================================================================

void test_passfail_basic_cases() {
    PassFailGrading g;
    CHECK_EQ_STR(g.letterFor(60.0, true), "YT");
    CHECK_EQ_STR(g.letterFor(59.99, true), "YZ");
    CHECK_EQ_STR(g.letterFor(85.0, false), "YZ");
    CHECK_EQ_STR(g.letterFor(100.0, true), "YT");
    CHECK_EQ_STR(g.letterFor(0.0, true), "YZ");
    CHECK_EQ_STR(g.letterFor(0.0, false), "YZ");
}

void test_passfail_rounding_boundary() {
    PassFailGrading g;
    CHECK_EQ_STR(g.letterFor(59.996, true), "YT");   // -> 60.00
    CHECK_EQ_STR(g.letterFor(59.995, true), "YT");   // -> 60.00
    CHECK_EQ_STR(g.letterFor(59.994, true), "YZ");   // -> 59.99
}

void test_passfail_clamp_and_invalid() {
    PassFailGrading g;
    CHECK_EQ_STR(g.letterFor(150.0, true), "YT");
    CHECK_EQ_STR(g.letterFor(150.0, false), "YZ");
    CHECK_THROWS(std::invalid_argument, g.letterFor(-0.01, true));
    CHECK_THROWS(std::invalid_argument, g.letterFor(NaN, true));
    CHECK_THROWS(std::invalid_argument, g.letterFor(INF, true));
    CHECK_THROWS(std::invalid_argument, g.letterFor(-INF, false));
}

void test_passfail_name_and_clone() {
    PassFailGrading g;
    CHECK_EQ_STR(g.getName(), "Yeterli/Yetersiz (YT/YZ)");
    ScopedPtr<PassFailGrading> c(g.clone());
    CHECK(c.get() != &g);
    CHECK_EQ_STR(c->letterFor(60.0, true), "YT");
}

void test_grading_policy_polymorphism() {
    LetterGrading letter;
    PassFailGrading passFail;
    const GradingPolicy* policies[2] = { &letter, &passFail };

    CHECK_EQ_STR(policies[0]->letterFor(67.0, true), "DC");
    CHECK_EQ_STR(policies[1]->letterFor(67.0, true), "YT");
    CHECK_EQ_STR(policies[0]->letterFor(67.0, false), "FF");
    CHECK_EQ_STR(policies[1]->letterFor(67.0, false), "YZ");

    for (int i = 0; i < 2; ++i) {
        ScopedPtr<GradingPolicy> c(policies[i]->clone());
        CHECK(c.get() != policies[i]);
        CHECK_EQ_STR(c->getName(), policies[i]->getName());
        CHECK_EQ_STR(c->letterFor(72.5, true), policies[i]->letterFor(72.5, true));
    }
    ScopedPtr<GradingPolicy> lc(letter.clone());
    CHECK(dynamic_cast<LetterGrading*>(lc.get()) != nullptr);
    ScopedPtr<GradingPolicy> pc(passFail.clone());
    CHECK(dynamic_cast<PassFailGrading*>(pc.get()) != nullptr);
}

// ============================================================================
//                                  MAIN
// ============================================================================

int main() {
    std::cout << "===== Grup Uyesi 1 Birim Testleri =====\n\n";

    // Exam
    runTest("Exam: gecerli kurulum ve getter'lar", test_exam_valid_construction_and_getters);
    runTest("Exam: varsayilan minScore = 0", test_exam_default_min_score_is_zero);
    runTest("Exam: agirlik/minScore sinir degerleri kabul", test_exam_weight_boundaries_accepted);
    runTest("Exam: gecersiz kurucu argumanlari -> invalid_argument", test_exam_invalid_constructor_arguments);
    runTest("Exam: validateScore sinirlari (0, 100, NaN, Inf)", test_exam_validate_score_boundaries);
    runTest("Exam: contribution hesabi", test_exam_contribution);
    runTest("Exam: isPassing minScore barajini kullanir", test_exam_is_passing_uses_min_score);
    runTest("Exam: clone derin kopya ve tur korunur", test_exam_clone_is_deep_and_preserves_type);

    // Homework
    runTest("Homework: gecerli kurulum ve getter'lar", test_homework_valid_construction_and_getters);
    runTest("Homework: varsayilan maxScore = 100", test_homework_default_max_score_is_100);
    runTest("Homework: gecersiz kurucu argumanlari -> invalid_argument", test_homework_invalid_constructor_arguments);
    runTest("Homework: validateScore sinirlari", test_homework_validate_score_boundaries);
    runTest("Homework: contribution maxScore'a gore olceklenir", test_homework_contribution_scales_by_max_score);
    runTest("Homework: isPassing varsayilan davranis", test_homework_is_passing_default_always_true_for_valid);
    runTest("Homework: clone", test_homework_clone);

    // Project
    runTest("Project: gecerli kurulum ve getter'lar", test_project_valid_construction_and_getters);
    runTest("Project: varsayilan bonus = 0", test_project_default_bonus_is_zero);
    runTest("Project: gecersiz kurucu argumanlari -> invalid_argument", test_project_invalid_constructor_arguments);
    runTest("Project: validateScore 100 + bonusLimit siniri", test_project_validate_score_with_bonus);
    runTest("Project: bonus ile agirliktan fazla katki", test_project_contribution_allows_bonus_over_weight);
    runTest("Project: isPassing ve clone", test_project_is_passing_and_clone);

    // Polimorfizm
    runTest("Assessment*: polimorfik davranis (Liskov)", test_assessment_polymorphism_through_base_pointer);
    runTest("Assessment*: clone dinamik turu korur", test_assessment_clone_via_base_preserves_dynamic_type);

    // LetterGrading
    runTest("LetterGrading: tum harf araliklari", test_letter_grading_all_ranges);
    runTest("LetterGrading: 2 basamak yuvarlama sinirlari", test_letter_grading_rounding_boundaries);
    runTest("LetterGrading: >100 degeri 100'e sabitlenir", test_letter_grading_clamps_over_100);
    runTest("LetterGrading: negatif/NaN/Inf -> invalid_argument", test_letter_grading_invalid_average_throws);
    runTest("LetterGrading: passed == false -> FF", test_letter_grading_not_passed_is_always_ff);
    runTest("LetterGrading: getName ve clone", test_letter_grading_name_and_clone);

    // PassFailGrading
    runTest("PassFailGrading: temel YT/YZ durumlari", test_passfail_basic_cases);
    runTest("PassFailGrading: yuvarlama siniri 59.995/59.996/59.994", test_passfail_rounding_boundary);
    runTest("PassFailGrading: clamp ve gecersiz deger", test_passfail_clamp_and_invalid);
    runTest("PassFailGrading: getName ve clone", test_passfail_name_and_clone);

    // GradingPolicy
    runTest("GradingPolicy*: Strategy polimorfizmi ve clone", test_grading_policy_polymorphism);

    return printSummary();
}
