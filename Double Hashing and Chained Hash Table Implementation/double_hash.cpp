#include "double_hash.h"
#include <iostream>
using namespace std;

doubleHash:: doubleHash (int n) {

table = new block[n];
tableSize = n;
cout << "success" << endl;
}

doubleHash::~doubleHash() {
    delete[] table;
    table = nullptr;
}


void doubleHash::store(block item) {
int searchIndex = search(item.hashID);
    if (searchIndex >= 0 || tableCount == tableSize) {
        cout << "failure" << endl;
        return;
    } else {
        int indexforInsertion = indextoInsert(item.hashID);
   
    table[indexforInsertion] = item;
    cout << "success" << endl;
    tableCount++;
    }
}

void doubleHash::corrupt(int ID) {
    int index = search(ID);
   if(index == -1) {
    cout << "failure" <<endl;
   } else {
    for (int i=0; i<500;i++) {
        table[index].array[i] = 0;
    }
    table[index].blockInput();
    cout << "success" <<endl;
   }

}

void doubleHash::validate(int ID) {
    int index = search(ID);
   if(index == -1) {
    cout << "failure" <<endl;
   } else {
    int newSum{};
    newSum = table[index].calcCheckSum();
    if (newSum == table[index].checkSum) {
        cout << "valid" << endl;
    } else {
        cout << "invalid" << endl;
    }
   }
}

void doubleHash::deleteBlock(int ID) {
   int deleteIndex = search(ID);
   if (deleteIndex == -1) {
    cout << "failure" << endl;
   }
   
   else {
     table[deleteIndex].hashID = -2;
      for (int i = 0; i < 500; ++i) {
        table[deleteIndex].array[i] = 0;
      }
      cout << "success" << endl;
      tableCount--;
   }
}

int doubleHash::search(int ID) {  
int h1 = ID%tableSize;

if (table[h1].hashID == ID) {
    return h1;
} else {
    int h2 = (ID/tableSize) % tableSize;
    if (h2%2 == 0) {
        h2++;
    }
   int i = 1; 
   
    while (table[(h1+i*h2)%tableSize].hashID != -1) {
        if (table[(h1+i*h2)%tableSize].hashID == ID) {
            break;
        }
        i++;
        if (i == tableSize) {
            return -1;
        }
    }
    if (table[(h1+i*h2)%tableSize].hashID == ID) {

      return (h1+i*h2)%tableSize;
    } else {

       return -1; 
    }
    
}
//check hash function 2
}

int doubleHash::indextoInsert(int ID) {
//calc h1
    int h1 = ID%tableSize;
    if (table[h1].hashID <0) {
        return h1; 
    }
//calc h2
    int h2 = (ID/tableSize) % tableSize;
    if (h2%2 == 0) {
        h2++;
    }
 
int i = 1; 
   
    while (table[(h1+i*h2)%tableSize].hashID >= 0) {
        i++;
       
    }
return (h1+i*h2)%tableSize;
}

