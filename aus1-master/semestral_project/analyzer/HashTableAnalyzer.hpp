#ifndef HASH_TABLE_ANALYZER_HPP
#define HASH_TABLE_ANALYZER_HPP

#include "../complexities/complexity_analyzer.hpp"
#include "../DuplicatesIgnorHashTable.hpp"

namespace cmx {

class HashTableInsertAnalyzer : public cmx::ComplexityAnalyzer<DuplicateIgnoringHashTable<int, int>> {
public:
    HashTableInsertAnalyzer();
protected:
    void growToSize(DuplicateIgnoringHashTable<int, int>& table, size_t size) override;
    void executeOperation(DuplicateIgnoringHashTable<int, int>& table) override;
};

class HashTableFindAnalyzer : public cmx::ComplexityAnalyzer<DuplicateIgnoringHashTable<int, int>> {
public:
    HashTableFindAnalyzer();
protected:
    void growToSize(DuplicateIgnoringHashTable<int, int>& table, size_t size) override;
    void executeOperation(DuplicateIgnoringHashTable<int, int>& table) override;
private:
    int m_findCounter = 0;
};

} // namespace cmx

#endif