#pragma once
#include <libds/adt/table.hpp>

/**
 * @brief Hash tabulka, ktora ignoruje duplicitne kluce.
 * 
 * Pri pokuse o vlozenie prvku s existujucim klucom sa prvok nevlozi.
 * Prvy vyskyt kluca zostava v tabulke.
 * 
 * @tparam K Typ kluca.
 * @tparam T Typ ukladanych dat.
 */
template<typename K, typename T>
class DuplicateIgnoringHashTable : public ds::adt::HashTable<K, T> {
public:
    using Base = ds::adt::HashTable<K, T>;
    
    DuplicateIgnoringHashTable() : Base() {}
    
     //rovnaky  kluc padne do rovnakeho bucketa, ale nepridam
    void insert(const K& key, const T& data) {
        T* existing = nullptr;
        if (this->tryFind(key, existing)) {
            // Duplicita prvy vyskyt(necham)
            return;
        }
        Base::insert(key, data);
    }
};