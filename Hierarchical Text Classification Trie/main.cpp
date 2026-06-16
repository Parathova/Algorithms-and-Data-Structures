#include "trie.h"
#include "illegal_exception.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

//Check if input is invalid (has uppercase) helper function
bool hasUppercase(const string &s) {
    //increment string and check if it has uppercase letters
    for (int i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            return true;
        }
    }
    return false;
}

int main() {

    //create Trie
    trie T;
    bool exitProgram = false;
    string command;
    //recieve input and execute program until user types "EXIT"
    while (exitProgram == false && cin >> command) {

        if (command == "EXIT") {

            exitProgram = true;

        //if input is LOAD, read filename and call class trie function to read file
        } else if (command == "LOAD") {

            string fileName;
            cin >> fileName;
            T.load(fileName);

            //if input is INSERT
        } else if (command == "INSERT") {

            //grab what you're inserting (the rest of the line)
            string restOfLine;
            getline(cin, restOfLine);

            //get rid of beginning space of restOfLine
            if (restOfLine.size() > 0 && restOfLine[0] == ' ') {
                restOfLine = restOfLine.substr(1);
            }
           
            try {
                 //check if input has any capitals
                if (hasUppercase(restOfLine)) {
                    throw illegal_exception();
                }
                //make new stream to read from using rest of line 
                vector<string> labels;
                string label;
                istringstream stream(restOfLine);
                //split words by , and push to labels vector 
                while (getline(stream, label, ',')) {
                    labels.push_back(label);
                }
                //call insert function from trie class on the vector 
                T.insert(labels);

                //if we got an illegal arguement print it 
            } catch (illegal_exception &e) {
                cout << "illegal argument" << endl;
            }
            //if input is ERASE 
        } else if (command == "ERASE") {
            //grab the rest of the line 
            string restOfLine;
            getline(cin, restOfLine);
            //get rid of leading space 
            if (restOfLine.size() > 0 && restOfLine[0] == ' ') {
                restOfLine = restOfLine.substr(1);
            }
            
            try {
                //check if input is valid with no capitals 
                if (hasUppercase(restOfLine)) {
                    throw illegal_exception();
                }
                //seperate restOfLine words into labels vector, use "," as seperator
                vector<string> labels;
                string label;
                istringstream stream(restOfLine);

                while (getline(stream, label, ',')) {
                    labels.push_back(label);
                }
                //call trie erase helper function 
                T.erase(labels);
                //if there was an illegal arguement print it 
            } catch (illegal_exception &e) {
                cout << "illegal argument" << endl;
            }
            //if input is CLASSIFY
        } else if (command == "CLASSIFY") {
            //get rest of the line 
            string restOfLine;
            getline(cin, restOfLine);
            //eliminate leading space from restOfLine
            if (restOfLine.size() > 0 && restOfLine[0] == ' ') {
                restOfLine = restOfLine.substr(1);
            }
            //check if input is valid and has no uppercase letters 
            try {

                if (hasUppercase(restOfLine)) {
                    throw illegal_exception();
                }
                //call trie helper function classify
                T.classify(restOfLine);
                //if there was an illegal arguement print it 
            } catch (illegal_exception &e) {
                cout << "illegal argument" << endl;
            }
        // if user input was PRINT call trie helper function print
        } else if (command == "PRINT") {

            T.print();
            // if user input was EMPTY call trie helper function empty
        } else if (command == "EMPTY") {

            T.empty();
            // if user input was CLEAR call trie helper function clear
        } else if (command == "CLEAR") {

            T.clear();
            // if user input was SIZE call trie helper function size
        } else if (command == "SIZE") {

            T.size();

        }
    }

    return 0;
}
