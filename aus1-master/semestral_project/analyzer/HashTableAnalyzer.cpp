#include "HashTableAnalyzer.hpp"

namespace cmx {

// --- Insert Analyzer ---

HashTableInsertAnalyzer::HashTableInsertAnalyzer() 
    : cmx::ComplexityAnalyzer<DuplicateIgnoringHashTable<int, int>>("HashTableInsertAnalyzer") {}

void HashTableInsertAnalyzer::growToSize(DuplicateIgnoringHashTable<int, int>& table, size_t size) {
    // Naplnime tabulku po aktualnu velkost
    while (table.size() < size) {
        table.insert(static_cast<int>(table.size()), static_cast<int>(table.size()));
    }
}

void HashTableInsertAnalyzer::executeOperation(DuplicateIgnoringHashTable<int, int>& table) {
    // Vlozime novy prvok s novym klucom
    table.insert(static_cast<int>(table.size()), static_cast<int>(table.size()));
}

// --- Find Analyzer ---

HashTableFindAnalyzer::HashTableFindAnalyzer()
    : cmx::ComplexityAnalyzer<DuplicateIgnoringHashTable<int, int>>("HashTableFindAnalyzer") {}

void HashTableFindAnalyzer::growToSize(DuplicateIgnoringHashTable<int, int>& table, size_t size) {
    while (table.size() < size) {
        table.insert(static_cast<int>(table.size()), static_cast<int>(table.size()));
    }
    m_findCounter = 0;
}

void HashTableFindAnalyzer::executeOperation(DuplicateIgnoringHashTable<int, int>& table) {
    // Hladame existujuci prvok
    int* val = nullptr;
    table.tryFind(m_findCounter % table.size(), val);
    m_findCounter++;
}

} // namespace cmx