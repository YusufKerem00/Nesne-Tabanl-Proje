/*
 * Dosya   : test_member1.cpp
 * Yazar   : Salih Bilgic
 * Tarih   : 28.12.2026
 */

#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

int passedCount = 0;
int totalCount = 0;


void check(bool condition, const std::string& name) {
    ++totalCount;
    if (condition) ++passedCount;
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << name << "\n";
}


bool near(double a, double b) {
    return std::fabs(a - b) < 1e-9;
}


template <typename E, typename F>
void checkThrows(F action, const std::string& name) {
    bool caught = false;
    try {
        action();
    } catch (const E&) {
        caught = true;
    } catch (...) {
    }
    check(caught, name);
}


void testAssessments() {
    Exam exam("Final", 50.0, 40.0);
    check(near(exam.contribution(60.0), 30.0), "Exam: 60 puan, %50 agirlik -> 30");
    check(exam.isPassing(40.0) && !exam.isPassing(39.99), "Exam: minScore siniri");

    Homework homework("Odev", 20.0, 10.0);
    check(near(homework.contribution(8.0), 16.0), "Homework: 8/10, %20 agirlik -> 16");
    check(homework.isPassing(0.0), "Homework: isPassing varsayilan olarak true");

    Project project("Proje", 30.0, 10.0);
    check(near(project.getMaxScore(), 110.0), "Project: ust sinir 100 + bonusLimit");
    check(near(project.contribution(110.0), 33.0), "Project: bonus katkiya yansir");
}


void testInvalidValues() {
    checkThrows<std::invalid_argument>([] { Exam("Vize", 0.0); }, "Agirlik 0 reddedilir");
    checkThrows<std::invalid_argument>([] { Exam("Vize", 100.01); }, "Agirlik 100 ustu reddedilir");
    checkThrows<std::invalid_argument>([] { Exam("Vize", 30.0, 101.0); }, "Gecersiz minScore reddedilir");
    checkThrows<std::invalid_argument>([] { Homework("Odev", 20.0, 0.0); }, "maxScore 0 reddedilir");
    checkThrows<std::invalid_argument>([] { Project("Proje", 30.0, -1.0); }, "Negatif bonusLimit reddedilir");

    checkThrows<std::out_of_range>([] { Exam("Vize", 30.0).validateScore(-1.0); }, "Negatif not reddedilir");
    checkThrows<std::out_of_range>([] { Exam("Vize", 30.0).validateScore(100.01); }, "Exam: 100 ustu not reddedilir");
    checkThrows<std::out_of_range>([] { Homework("Odev", 20.0, 10.0).validateScore(10.01); }, "Homework: maxScore ustu reddedilir");
    checkThrows<std::out_of_range>([] { Project("Proje", 30.0, 10.0).validateScore(110.01); }, "Project: bonus ustu reddedilir");
}


void testGradingPolicies() {
    const double limits[] = {90, 85, 80, 75, 70, 65, 60, 50};
    const std::string letters[] = {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};
    LetterGrading letter;
    for (int i = 0; i < 8; ++i) {
        check(letter.letterFor(limits[i], true) == letters[i] &&
              letter.letterFor(limits[i] - 0.01, true) == letters[i + 1],
              "LetterGrading: " + letters[i] + " / " + letters[i + 1] + " siniri");
    }
    check(letter.letterFor(89.995, true) == "AA", "LetterGrading: iki ondaliga yuvarlar");
    check(letter.letterFor(95.0, false) == "FF", "LetterGrading: passed false -> FF");

    PassFailGrading passFail;
    check(passFail.letterFor(60.0, true) == "YT", "PassFailGrading: 60 -> YT");
    check(passFail.letterFor(59.99, true) == "YZ", "PassFailGrading: 59.99 -> YZ");
    check(passFail.letterFor(95.0, false) == "YZ", "PassFailGrading: passed false -> YZ");
}


std::string sampleGrade(double finalScore, double& average) {
    Exam midterm("Midterm", 30.0);
    Homework homework("Homework", 20.0, 10.0);
    Exam finalExam("Final", 50.0, 40.0);
    const Assessment* items[] = {&midterm, &homework, &finalExam};
    const double scores[] = {70.0, 8.0, finalScore};

    average = 0.0;
    bool passed = true;
    for (int i = 0; i < 3; ++i) {
        average += items[i]->contribution(scores[i]);
        passed = passed && items[i]->isPassing(scores[i]);
    }
    return LetterGrading().letterFor(average, passed);
}


void testSampleFromGuide() {
    double average = 0.0;
    check(sampleGrade(60.0, average) == "DC" && near(average, 67.0), "Yonerge ornegi: 67.00 -> DC");
    check(sampleGrade(35.0, average) == "FF", "Yonerge ornegi: final 35 -> FF");
}


void testClone() {
    Project project("Proje", 30.0, 10.0);
    const Assessment& original = project;
    Assessment* copy = original.clone();
    check(copy != &original && copy->getType() == "Project" && copy->getName() == "Proje" &&
          near(copy->getWeight(), 30.0) && near(copy->getMaxScore(), 110.0),
          "Assessment: clone ozellikleri korur");
    delete copy;

    PassFailGrading passFail;
    const GradingPolicy& policy = passFail;
    GradingPolicy* policyCopy = policy.clone();
    check(policyCopy != &policy && policyCopy->letterFor(60.0, true) == "YT",
          "GradingPolicy: clone turu korur");
    delete policyCopy;
}

int main() {
    testAssessments();
    testInvalidValues();
    testGradingPolicies();
    testSampleFromGuide();
    testClone();

    std::cout << "\nToplam: " << passedCount << "/" << totalCount << " test basarili\n";
    return passedCount == totalCount ? 0 : 1;
}
