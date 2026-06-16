#include "block.h"
#include <iostream>
using namespace std;

block::block () {}

block::~block() {}

void block::calcKey(int ID) {
    hashID = ID;
}

int block::calcCheckSum() {
    int sum{};

    for (int i = 0; i <500; i++) {
        sum += array[i];
    }
  return sum;
}
void block::updateCheckSum(int newCheckSum){ 
    checkSum = newCheckSum;
}

void block::blockInput() {

    for (int i=0; i<500; i++) {
        char temp;
        temp = cin.get();

        if (temp == '!') {
            break;
        } else {
            array[i] = temp;
        }
    }
}
