#pragma once
#include "block.h"


class doubleHash {

    public:
    doubleHash(int n);
    ~doubleHash();
    int search (int ID);
    void store(block item); 
    void deleteBlock(int ID);
    void corrupt(int ID);
    void validate(int ID);

    private:
    block* table = nullptr;
    int tableSize{0};
    int tableCount{0};
    int indextoInsert(int ID);
};
