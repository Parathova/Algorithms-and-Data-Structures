#pragma once
#include <iostream>
#include <vector>
#include <string>

class doubleHash;
class chainHash;

class block {
    public:
    block();
    ~block();
    void blockInput();
    char array[500]{};
    
    int hashID{-1}; // -1 is empty, -2 is deleted 
    void calcKey(int ID); 
    int calcCheckSum();
    void updateCheckSum(int newCheckSum); 
    
    
    private:
    friend class doubleHash;
    friend class chainHash;
    int checkSum{};

};