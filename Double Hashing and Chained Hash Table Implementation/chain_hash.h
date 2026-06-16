#pragma once
#include <iostream>
#include <vector>
#include "block.h"

class chainHash {
public:
    chainHash(int n);
    ~chainHash();
    int chainSearch (int ID);
    void chainStore(block item); //store block class 
    void chainDeleteBlock(int ID);
    void chainCorrupt(int ID);
    void chainValidate(int ID);
    void chainPrint(int index);

    private:
    std::vector<block>* table = nullptr;
    int tableSize{};
   
};