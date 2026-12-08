#include "list_analyzer.hpp"

int main() {
    cmx::VectorInsertAnalyzer analyzer;
    analyzer.setStepSize(10000);
    analyzer.setOutputDirectory(".");   //vsetky vystupne subory da do adresara kde spustame projekt
    analyzer.analyze();

    cmx::VectorRemoveFrontAnalyzer eraseAnalyzer;
    eraseAnalyzer.setStepSize(10000);
    eraseAnalyzer.setOutputDirectory(".");
    eraseAnalyzer.analyze();

    return 0;
}   //spustenie. vytvorenie analyzatora
