#include "Loader.hpp"

// Pre-order iterator pre hierarchiu(Level 2)
//dopredny iterator, ktory prechadza hierarchiou v poradi root -> prvy syn -> jeho synovia -> dalsi syn
class PreOrderIterator {
private:
    TerritorialHierarchy* hierarchy;
    TerritorialBlock* current;
    TerritorialBlock* root;

    bool started;
    bool finished; 

    /**
     * @brief Najde nasledujuci vrchol v pre-order poradi.
     * @param node Aktualny vrchol.
     * @return Nasledujuci vrchol alebo nullptr.
     */
    TerritorialBlock* getNext(TerritorialBlock* node) {
        if (!node || finished) return nullptr;
        
        // Ak ma synov, ide do prveho syna
        if (hierarchy->degree(*node) > 0) {
            return hierarchy->accessSon(*node, 0);
        }
        
        // Inak ide hore a hlada dalsieho surodenca
        TerritorialBlock* parent = node->parent;
        while (parent != nullptr) {
            // ak sme dosli na uroven root-u, KONIEC
            if (parent == root) {
                // Skontroluj, ci ma parent dalsieho surodenca po node
                size_t childCount = hierarchy->degree(*parent);
                for (size_t i = 0; i < childCount - 1; i++) {
                    if (hierarchy->accessSon(*parent, i) == node) {
                        // Ma dalsieho surodenca, vrat ho
                        return hierarchy->accessSon(*parent, i + 1);
                    }
                }
                // Nema dalsieho surodenca, koniec
                finished = true;
                return nullptr;
            }
            
            size_t childCount = hierarchy->degree(*parent);
            for (size_t i = 0; i < childCount - 1; i++) {
                if (hierarchy->accessSon(*parent, i) == node) {
                    return hierarchy->accessSon(*parent, i + 1);
                }
            }
            node = parent;
            parent = node->parent;
        }
        
        finished = true;
        return nullptr;
    }

public:
    PreOrderIterator(TerritorialHierarchy* h, TerritorialBlock* start) 
        : hierarchy(h), current(start), root(start), started(false), finished(false) {}
    
    TerritorialUnit& operator*() { return current->data; }
    const TerritorialUnit& operator*() const { return current->data; }
    TerritorialUnit* operator->() { return &current->data; }
    
    PreOrderIterator& operator++() {
    if (!started) {
        started = true;
        current = getNext(current); 
        return *this;
    }
    if (!finished) {
        TerritorialBlock* next = getNext(current);
        if (next == root) {  // ak sa vracia na root, koniec
            finished = true;
            current = nullptr;
        } else {
            current = next;
        }
    }
    return *this;
}
    
    bool operator!=(const PreOrderIterator& other) const {
        if (finished && other.current == nullptr) return false;
        if (other.finished && current == nullptr) return false;
        return current != other.current;
    }
    
    bool operator==(const PreOrderIterator& other) const {
        return current == other.current;
    }
    /** @brief Vrati aktualny vrchol hierarchie. */
    TerritorialBlock* getBlock() const { return current; }
};