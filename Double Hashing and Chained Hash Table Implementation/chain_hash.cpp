#include "chain_hash.h"
#include <iostream>
#include <vector> 
using namespace std;

void chainHash::chainPrint(int index) {

        if (table[index].size() == 0) {
            cout << "chain is empty" <<endl;
        } else {
            for (int i =0; i < table[index].size()-1; i++) {
                cout << table[index][i].hashID << " ";
            }
              cout << table[index][table[index].size()-1].hashID << endl;
            
        }
}

chainHash::chainHash(int n) {
    table = new vector<block>[n];
    tableSize = n; 
    cout << "success" << endl;
}

chainHash::~chainHash() {
    delete[] table;
    table = nullptr;
}

int chainHash::chainSearch(int ID) {

int h1 = ID%tableSize;

for (int i = 0; i < table[h1].size(); i++) {
    if (table[h1][i].hashID == ID) {
        return i;
    }
} 
return -1; //if it was not found 
}

void chainHash::chainStore(block item) {
    int searchIndex = chainSearch(item.hashID);
    if (searchIndex >= 0) {
        cout << "failure" << endl;
        return;
    } else {
        int h1 = item.hashID%tableSize;
        table[h1].push_back(item);
        cout << "success" << endl;
    }
}

void chainHash::chainDeleteBlock(int ID) {
    int h1 = ID%tableSize;
    int deleteIndex = chainSearch(ID);
   if (deleteIndex == -1) {
    cout << "failure" << endl;
   }
   
   else {
     table[h1].erase(table[h1].begin() + deleteIndex);
     cout << "success" << endl; 
   }   
}

void chainHash::chainCorrupt(int ID) {
    int h1 = ID%tableSize;
     int index = chainSearch(ID);
   if(index == -1) {
    cout << "failure" <<endl;
   } else {
    for (int i=0; i<500;i++) {
        table[h1][index].array[i] = 0;
    }
    table[h1][index].blockInput();
    cout << "success" <<endl;
   }
}

void chainHash::chainValidate(int ID) {

        int index = chainSearch(ID);
   if(index == -1) {
    cout << "failure" <<endl;
   } else {
    int h1 = ID%tableSize;
    int newSum{};
    newSum = table[h1][index].calcCheckSum();
    if (newSum == table[h1][index].checkSum) {
        cout << "valid" << endl;
    } else {
        cout << "invalid" << endl;
    }
   }
}