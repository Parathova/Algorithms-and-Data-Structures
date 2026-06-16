#include <iostream>
#include <vector>
#include <string>
#include "double_hash.h"
#include "chain_hash.h"
using namespace std;

int main () {

    bool exit = false;
    bool doubleHashtype = false; 
    doubleHash* instance = nullptr; 
    chainHash* chainInstance = nullptr; 
    bool chainHashType = false;
    int inputSize{};
    string input;
    cin >> input;
    if (input == "NEW") {
        cin >> inputSize; 
        int hashType;
        cin >> hashType;
        if (hashType == 0) {
            //call open adressing double hash
            instance = new doubleHash (inputSize);
            doubleHashtype = true;
        } else if (hashType == 1) {
            //call chaining
            chainInstance = new chainHash(inputSize);
            chainHashType = true;
        }
    }
    while (exit == false) {
         cin >> input;
        if (input == "EXIT") {
            exit = true;
        }
        if (doubleHashtype == true) {
        if (input == "STORE") {
            int newKey;
            cin >> newKey;
            block* newItem = new block();
            newItem->calcKey(newKey);
            newItem -> blockInput();
            int checkSum = newItem->calcCheckSum();
            newItem->updateCheckSum(checkSum);
            instance -> store(*newItem);
            delete newItem; //it's already copied in, no need. 

        } else if (input == "SEARCH") {
            int key;
            cin >> key;
            int find{};
           find = instance -> search(key);
           if (find == -1) {
            cout << "not found" << endl;
            } else {
                cout << "found " << key << " in " << find << endl;
            }
        } else if (input == "DELETE") {
            int key;
            cin >> key;
            instance -> deleteBlock(key);
        } else if (input == "CORRUPT") {
            int key;
            cin >> key;
            instance -> corrupt(key);
        } else if (input == "VALIDATE") {
            int key;
            cin >> key;
            instance -> validate(key);
        }
    } else if (chainHashType == true) {
        if (input == "SEARCH") {
            int key;
            cin >> key;
            int find{};
           find = chainInstance -> chainSearch(key);
           if (find == -1) {
            cout << "not found" << endl;
            } else {
                cout << "found " << key << " in " << key%inputSize << endl;
            }
        } else if (input == "STORE") {
            int newKey;
            cin >> newKey;
            block* newItem = new block();
            newItem->calcKey(newKey);
            newItem -> blockInput();
            int checkSum = newItem->calcCheckSum();
            newItem->updateCheckSum(checkSum);
            chainInstance -> chainStore(*newItem);
        }  else if (input == "CORRUPT") {
            int key;
            cin >> key;
            chainInstance -> chainCorrupt(key);
    } else if (input == "VALIDATE") {
            int key;
            cin >> key;
            chainInstance -> chainValidate(key);
        }
        else if (input == "PRINT") {
             int index;
            cin >> index;
            chainInstance -> chainPrint(index); 
        }  else if (input == "DELETE") {
            int key;
            cin >> key;
            chainInstance -> chainDeleteBlock(key);
        }
}
   
}

instance = nullptr; 
chainInstance = nullptr; 
 return 0;
}