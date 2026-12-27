/*
 * Dosya   : CourseStatus.h
 * Yazar   : Yusuf Kerem Erdem
 * Tarih   : 26.12.2026
 * Aciklama: Dersin bulundugu asamayi gosteren CourseStatus enum tanimi
 *           (Open: kayda acik, Grading: not girisi, Finalized: notlar
 *           kesinlesti).
 */


#ifndef COURSESTATUS_H
#define COURSESTATUS_H



enum class CourseStatus{

    Open,
    Grading,
    Finalized

};

inline const char* courseStatustoString(CourseStatus status){
    switch(status){
        case CourseStatus::Open: 
        return "Acik";

        case CourseStatus::Grading:
        return "Not Girisi";

        case CourseStatus::Finalized:
        return "Kesinlesti";
    }
    return "Bilinmiyor";
}
























#endif
