#include "Loader.hpp"   // TerritorialBlock, TerritorialHierarchy

/**
 * @brief Navigator(iterator) pre pohyb po hierarchii uzemnych jednotiek.
 * 
 * Udrziava aktualnu poziciu v hierarchii a umoznuje pohyb
 * na rodica alebo na konkretneho syna.
 */
class HierarchyNavigator {
private:
    TerritorialHierarchy* hierarchy;        //cela hierarchy
    TerritorialBlock* current;              //current vrchol

public:
    /**
     * @brief Vytvori navigator na danom startovacom vrchole.
     * @param h Hierarchia.
     * @param start Startovaci vrchol.
     */
    HierarchyNavigator(TerritorialHierarchy* h, TerritorialBlock* start)
        : hierarchy(h), current(start) {}

    /** @brief Zisti, ci sa da presunut na rodica. */
    bool canMoveUp() const {
        return current->parent != nullptr;
    }

    /** @brief Presunie sa na rodica aktualneho vrcholu. */
    void moveToParent() {
        if (canMoveUp()) current = current->parent;
    }

    /** @brief Vrati pocet synov aktualneho vrcholu. */
    size_t getChildrenCount() const {
        return hierarchy->degree(*current);  // použijeme degree z hierarchie
    }

    /** @brief Zisti, ci sa da presunut na syna s danym indexom. */
    bool canMoveToChild(size_t index) const {
        return index < getChildrenCount();
    }

    /** @brief Presunie sa na syna s danym indexom. */
    void moveToChild(size_t index) {
        if (canMoveToChild(index))
            current = hierarchy->accessSon(*current, index);  // použijeme accessSon
    }

     /** @brief Vrati odkaz na data aktualneho vrcholu. */
    TerritorialUnit& getData() {
        return current->data;
    }
    const TerritorialUnit& getData() const {
        return current->data;
    }

    /** @brief Vrati ukazovatel na aktualny vrchol hierarchie. */
    TerritorialBlock* getCurrentBlock() {
        return current;
    }
    const TerritorialBlock* getCurrentBlock() const {
        return current;
    }

    /** @brief Vrati nazov syna s danym indexom. */
    std::string getChildName(size_t index) const {
        if (!canMoveToChild(index)) return "";
        TerritorialBlock* child = hierarchy->accessSon(*current, index);
        return child->data.getName();
    }

    /** @brief Vrati typ syna s danym indexom. */
    TerritorialUnit::Type getChildType(size_t index) const {
        if (!canMoveToChild(index)) return TerritorialUnit::TOWN;
        TerritorialBlock* child = hierarchy->accessSon(*current, index);
        return child->data.getType();  
    }
};