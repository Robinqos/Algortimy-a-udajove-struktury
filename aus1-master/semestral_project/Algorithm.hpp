#ifndef ALGORITHM_HPP
#define ALGORITHM_HPP

/**
 * @brief Univerzalny algoritmus na spracovanie udajov.
 * 
 * Prechadza sekvenciu od first po last a pre kazdy prvok, ktory
 * splna predikat, zavola procesor.
 * 
 * @tparam InputIt Typ iteratora (napr. begin/end vektora alebo ImplicitSequence)
 * @tparam Predicate Typ predikatu (funkcia vracajuca bool)
 * @tparam Processor Typ procesora (funkcia spracujuca prvok)
 * @param first Iterator na prvy prvok
 * @param last Iterator za posledny prvok
 * @param pred Predikat - lambda funkcia, ktora vrati true ak sa ma prvok spracovat
 * @param proc Procesor - lambda funkcia, ktora spracuje vyhovujuci prvok
 */
template <typename InputIt, typename Predicate, typename Processor>
void process(InputIt first, InputIt last, Predicate pred, Processor proc) {
    for (auto it = first; it != last; ++it) {
        if (pred(*it)) {
            proc(*it);
        }
    }
}

#endif