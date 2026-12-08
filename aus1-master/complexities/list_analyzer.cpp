#include "list_analyzer.hpp"

namespace cmx {

VectorAnalyzer::VectorAnalyzer(const std::string &name) : ComplexityAnalyzer(name) {
}

void VectorAnalyzer::growToSize(std::vector<int> &vec, size_t size) {
    while (vec.size() < size) {
        vec.push_back(7); //je jedno ake cislo, lebo je to operacia s celymi cislami
    }
}

// ----

VectorInsertAnalyzer::VectorInsertAnalyzer() : VectorAnalyzer("VectorInsertAnalyzer") {

}

void VectorInsertAnalyzer::executeOperation(std::vector<int> &vec) {
    vec.insert(vec.begin(), 7);     
}

VectorRemoveFrontAnalyzer::VectorRemoveFrontAnalyzer() : VectorAnalyzer("VectorRemoveAnalyzer") {

}
void VectorRemoveFrontAnalyzer::executeOperation(std::vector<int> &vec) {
    vec.erase(vec.begin());
}
} // namespace cmx
