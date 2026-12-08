#ifndef COMPLEXITIES_LIST_ANALYZER_HPP
#define COMPLEXITIES_LIST_ANALYZER_HPP

#include "complexity_analyzer.hpp"

#include <random>
#include <vector>

namespace cmx {

class VectorAnalyzer : public ComplexityAnalyzer<std::vector<int>> {
public:
    VectorAnalyzer(const std::string &name);

protected:
    void growToSize(std::vector<int> &vec, size_t size) override;
};


class VectorInsertAnalyzer : public VectorAnalyzer {
public:
    VectorInsertAnalyzer();

protected:
    void executeOperation(std::vector<int> &vec) override;
};

class VectorRemoveFrontAnalyzer : public VectorAnalyzer {
    public:
    VectorRemoveFrontAnalyzer();
    protected:
    void executeOperation(std::vector<int> &vec) override;
};

} // namespace cmx

#endif
