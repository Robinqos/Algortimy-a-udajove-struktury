#ifndef LIBDS_ADT_SORTS_HPP
#define LIBDS_ADT_SORTS_HPP

#include <libds/adt/array.hpp>
#include <libds/adt/queue.hpp>
#include <libds/amt/implicit_sequence.hpp>

#include <algorithm>
#include <cmath>
#include <functional>
#include <type_traits>


namespace ds::adt {


/**
 * @brief Abstract base for all sorting algorithms operating on an implicit sequence.
 * @tparam T The element type to be sorted; must support operator< for the default comparator.
 */
template<typename T>
struct Sort {
public:
    /**
     * @brief Sorts the sequence supplied comparator.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate; returns true if the first argument should precede the second.
     */
    virtual void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) = 0;

    /**
     * @brief Sorts the sequence in ascending order using the default operator< comparator.
     * @param is The implicit sequence to sort.
     */
    void sort(amt::ImplicitSequence<T> &is) {
        sort(is, [](const T &a, const T &b) -> bool { return a < b; });
    }
};

/**
 * @brief Selection sort: repeatedly finds the minimum element and swaps it into position.
 * @tparam T The element type to be sorted.
 */
template<typename T>
class SelectSort : public Sort<T> {
public:
    /**
     * @brief Sorts the sequence in-place using the selection sort algorithm.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate used to identify the minimum element.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) override;

    using Sort<T>::sort;
};

/**
 * @brief Insertion sort: builds a sorted prefix by shifting each element into its correct position.
 * @tparam T The element type to be sorted.
 */
template<typename T>
class InsertSort : public Sort<T> {
public:
    /**
     * @brief Sorts the sequence in-place using the insertion sort algorithm.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate used to determine insertion position.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) override;

    using Sort<T>::sort;
};

/**
 * @brief Bubble sort: repeatedly passes through the sequence swapping adjacent out-of-order pairs.
 * @tparam T The element type to be sorted.
 */
template<typename T>
class BubbleSort : public Sort<T> {
public:
    /**
     * @brief Sorts the sequence in-place using the bubble sort algorithm.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate; sorting stops early if no swaps occur.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) override;

    using Sort<T>::sort;
};

/**
 * @brief Quick sort: partitions the sequence around a pivot and recurses on each part.
 * @tparam T The element type to be sorted.
 */
template<typename T>
class QuickSort : public Sort<T> {
public:
    /**
     * @brief Sorts the sequence in-place using the quicksort algorithm.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate used during partitioning.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) override;

    using Sort<T>::sort;

private:
    /**
     * @brief Recursively partitions and sorts the sub-range [min, max] in-place.
     * @param is      The implicit sequence containing the sub-range.
     * @param compare A strict weak ordering predicate used during partitioning.
     * @param min     The inclusive lower index of the sub-range to sort.
     * @param max     The inclusive upper index of the sub-range to sort.
     */
    void quick(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare,
        std::size_t min,
        std::size_t max
    );
};

/**
 * @brief Heap sort: builds an in-place max-heap then repeatedly extracts the maximum element.
 * @tparam T The element type to be sorted.
 */
template<typename T>
class HeapSort : public Sort<T> {
public:
    /**
     * @brief Sorts the sequence in-place using the heap sort algorithm.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate used to maintain the heap invariant.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) override;

    using Sort<T>::sort;
};

/**
 * @brief Shell sort: generalises insertion sort by sorting elements separated by decreasing gaps.
 * @tparam T The element type to be sorted.
 */
template<typename T>
class ShellSort : public Sort<T> {
public:
    /**
     * @brief Sorts the sequence in-place using the shell sort algorithm with a logarithmic gap sequence.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate used during gapped insertion passes.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) override;

    using Sort<T>::sort;

private:
    /**
     * @brief Performs a single pass of gapped insertion sort with gap size @p k, then recurses with k-1.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate used during element comparisons.
     * @param k       The current gap size; recursion terminates when k reaches 1.
     */
    void shell(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare,
        std::size_t k
    );
};

/**
 * @brief Radix sort: distributes elements into digit buckets digit-by-digit from least to most significant.
 * @tparam Key An integral type used as the sort key; non-integral keys trigger a static_assert.
 * @tparam T   The element type stored in the sequence.
 */
template<typename Key, typename T>
class RadixSort : public Sort<T> {
    static_assert(
        std::is_integral_v<Key>,
        "Radix sort supports only integral types.");

public:
    /**
     * @brief Constructs a RadixSort that uses the element itself as the key via std::identity.
     */
    RadixSort();

    /**
     * @brief Constructs a RadixSort with a custom key extraction function.
     * @param getKey A callable that extracts an integral key from an element of type T.
     */
    RadixSort(std::function<Key(const T&)> getKey);

    /**
     * @brief Sorts the sequence in-place using LSD radix sort on decimal digits.
     * @param is      The implicit sequence to sort.
     * @param compare Unused; radix sort derives order solely from the extracted integral key.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T&, const T&)> compare
    ) override;

    using Sort<T>::sort;

private:
    /** @brief Callable that extracts the integral sort key from an element. */
    std::function<Key(const T &)> m_getKey; 
};

/**
 * @brief Merge sort: repeatedly splits the sequence into two queues and merges them in sorted order.
 * @tparam T The element type to be sorted.
 */
template<typename T>
class MergeSort : public Sort<T> {
public:
    /**
     * @brief Sorts the sequence using the bottom-up merge sort algorithm.
     * @param is      The implicit sequence to sort.
     * @param compare A strict weak ordering predicate used when merging runs.
     */
    void sort(
        amt::ImplicitSequence<T> &is,
        std::function<bool(const T &, const T &)> compare
    ) override;

    using Sort<T>::sort;

private:
    /**
     * @brief Distributes elements from the merge queue alternately into the two working queues in runs of size @p n.
     * @param n The run length used to determine when to switch between the two queues.
     */
    void split(std::size_t n);

    /**
     * @brief Merges corresponding runs of size @p n from both working queues back into the merge queue.
     * @param compare A strict weak ordering predicate used to select the next element during merging.
     * @param n       The run length determining how many elements are taken from each queue per merge step.
     */
    void merge(
        std::function<bool(const T &, const T &)> compare,
        std::size_t n
    );

private:
    ImplicitQueue<T> *m_queue1 {nullptr};      /**< First working queue holding odd-numbered runs after split. */
    ImplicitQueue<T> *m_queue2 {nullptr};      /**< Second working queue holding even-numbered runs after split. */
    ImplicitQueue<T> *m_mergeQueue {nullptr};  /**< Queue holding the fully merged result after each merge pass. */
};

//----------

template<typename T>
void SelectSort<T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
    // Opakuj pre premennú i od 0 do veľkosť - 2
    for (std::size_t i = 0; i + 1 < is.size(); ++i) {
        // definuj premennú min ⇐ i
        std::size_t min = i;
        
        // Opakuj pre premennú j od i + 1 do veľkosť - 1
        for (std::size_t j = i + 1; j < is.size(); ++j) {
            // Ak (porovnaj(is→sprístupni(j)→dáta, is→sprístupni(min)→dáta)) potom
            if (compare(is.access(j)->data, is.access(min)->data)) {
                // min ⇐ j
                min = j;
            }
        }
        
        // vymeň(is→sprístupni(i)→dáta, is→sprístupni(min)→dáta)
        std::swap(is.access(i)->data, is.access(min)->data);
    }
}

template<typename T>
void InsertSort<T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
    (void)is;
    (void)compare;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void BubbleSort<T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
    (void)is;
    (void)compare;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void QuickSort<T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
    (void)is;
    (void)compare;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void QuickSort<T>::quick(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare,
    std::size_t min,
    std::size_t max
) {
    (void)is;
    (void)compare;
    (void)min;
    (void)max;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void HeapSort<T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
     if (is.size() <= 1) return;

    // --- Budovanie max-haldy (heapify od koreňa) ---
    // Opakuj pre i od 1 do veľkosť - 1
    for (std::size_t i = 1; i < is.size(); ++i) {
        bool vymena;
        std::size_t aktualny = i;
        // Opakuj
        do {
            vymena = false;
            std::size_t otec = (aktualny - 1) / 2;
            // Ak aktuálny > 0 a compare(otec, aktuálny) = true
            // (otec má ísť PRED aktuálny, ale je menší)
            if (aktualny > 0 && compare(is.access(otec)->data, is.access(aktualny)->data)) {
                std::swap(is.access(aktualny)->data, is.access(otec)->data);
                aktualny = otec;
                vymena = true;
            }
        } while (vymena);
    }

    // --- Zoraďovanie ---
    // Opakuj pre i od veľkosť - 1 do 1
    for (std::size_t i = is.size() - 1; i > 0; --i) {
        // Vymeň koreň s posledným prvkom
        std::swap(is.access(0)->data, is.access(i)->data);

        // Oprav haldu (heapify dole)
        bool vymena;
        std::size_t aktualny = 0;
        do {
            vymena = false;
            std::size_t lavy = 2 * aktualny + 1;
            std::size_t pravy = 2 * aktualny + 2;
            std::size_t max;

            // Určenie max z ľavého a pravého syna
            if (lavy < i && pravy < i) {
                // compare(pravy, lavy) → ak pravy ma ist PRED lavym, vrat lavy
                if (compare(is.access(pravy)->data, is.access(lavy)->data))
                    max = lavy;
                else
                    max = pravy;
            }
            else if (lavy < i) {
                max = lavy;
            }
            else {
                max = pravy;  // bude >= i, čiže neprejde podmienka nižšie
            }

            // Ak max < i a compare(aktualny, max) = true (aktualny ma ist PRED max, ale je mensi)
            if (max < i && compare(is.access(aktualny)->data, is.access(max)->data)) {
                std::swap(is.access(aktualny)->data, is.access(max)->data);
                aktualny = max;
                vymena = true;
            }
        } while (vymena);
    }
}

template<typename T>
void ShellSort<T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
    (void)is;
    (void)compare;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void ShellSort<T>::shell(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare,
    std::size_t k
) {
    (void)is;
    (void)compare;
    (void)k;
    throw std::runtime_error("Not implemented yet.");
}

template<typename Key, typename T>
RadixSort<Key, T>::RadixSort() :
    m_getKey([](const auto &x) { return x; })
{
}

template<typename Key, typename T>
RadixSort<Key, T>::RadixSort(std::function<Key(const T &)> getKey) :
    m_getKey(getKey) {
}

template<typename Key, typename T>
void RadixSort<Key, T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
    (void)is;
    (void)compare;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void MergeSort<T>::sort(
    amt::ImplicitSequence<T> &is,
    std::function<bool(const T &, const T &)> compare
) {
    (void)is;
    (void)compare;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void MergeSort<T>::split(std::size_t n) {
    (void)n;
    throw std::runtime_error("Not implemented yet.");
}

template<typename T>
void MergeSort<T>::merge(
    std::function<bool(const T &, const T &)> compare,
    std::size_t n
) {
    (void)compare;
    (void)n;
    throw std::runtime_error("Not implemented yet.");
}


} // namespace ds::adt

#endif
