#include "HashTableAnalyzer.hpp"

int main() {
    // Analyza operacie insert
    cmx::HashTableInsertAnalyzer insertAnalyzer;
    insertAnalyzer.setStepSize(1000);       // 1000 prvkov na krok
    insertAnalyzer.setStepCount(10);          // 10 krokov = 10 000 az 100 000 prvkov
    insertAnalyzer.setReplicationCount(20);  // 20 opakovani pre spolahlivost
    insertAnalyzer.setOutputDirectory(".");
    insertAnalyzer.analyze();

    // Analyza operacie find
    cmx::HashTableFindAnalyzer findAnalyzer;
    findAnalyzer.setStepSize(1000);
    findAnalyzer.setStepCount(10);
    findAnalyzer.setReplicationCount(20);
    findAnalyzer.setOutputDirectory(".");
    findAnalyzer.analyze();

    return 0;
}