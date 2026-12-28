/*
 * Dosya   : CollectionUtils.h
 * Yazar   : Yusuf Kerem Erdem
 * Tarih   : 26.12.2026
 * Aciklama: Vector'ler uzerinde ID ile arama, isaretci kontrolu ve toplu
 *           silme yapan sablon (template) fonksiyonlar ile yuvarlama
 *           fonksiyonu.
 */


#ifndef COLLECTIONUTILS_H
#define COLLECTIONUTILS_H

#include <cmath>
#include <cstddef>
#include <vector>


namespace CollectionUtils{
    inline double roundToTwoDecimals(double value){
        return std::floor(value * 100.0 + 0.5 + 1e-9) / 100.0;
    }


    template <typename T>

    T* findByID(std::vector<T>& items, int id){
        for(std::size_t i = 0; i<items.size(); i++){
            if(items[i].getID() == id){
                return &items[i];
            }
        }
        return nullptr;
    }

    template <typename T>
    const T* findByID(const std::vector<T>& items, int id){
        for(std::size_t i = 0; i<items.size(); i++){
            if(items[i].getID() == id){
                return &items[i];
            }
        }
        return nullptr;
    }

    template <typename T>
    bool containsPtr(const std::vector<T*>& items, const T* ptr){
        for(std::size_t i = 0; i<items.size(); ++i){
            if(items[i] == ptr){
                return true;
            }
        }
        return false;
    }

    template<typename T>
    void deleteAll(std::vector<T*>& items) noexcept{
        for(std::size_t i = 0; i< items.size();++i){
            delete items[i];
            items[i] = nullptr;
        }
        items.clear();
    }
}


#endif