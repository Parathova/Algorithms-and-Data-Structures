#include "ece250_socket.h"
#include "node.h"
#include <iostream>
#include <sstream> 
#include <string> 
#include <vector> 
using namespace std;

class trie {
public:
    trie(); //constructor
   ~trie();  //destructor 
   void load (string filename); //corresponding to LOAD input (load file and insert into trie)
   void insert(vector<string> line); //corresponding to INSERT input (insert new classifications into trie)
   void erase(vector<string> line); //corresponding to ERASE input (erase classification in trie)
   void print(); //corresponding to PRINT input (print all classifications in trie)
   void empty(); //corresponding to EMPTY input (check if trie is empty)
   void clear(); //corresponding to CLEAR (delete all classifications from trie)
   void size();  //corresponding to SIZE (print number of classifications in trie)
   void classify(string input); //corresponding to CLASSIFY (classify input phrase using classifier)
   void clearDFS(node* current); //corresponding to CLEAR (deletes all classifications in trie)


private: 
int trieSize{}; //count to track size of trie
node* findChildren(node* parent, string child); //helper function to check if child is a child of parent at node address 
void insertNewBranch(node* traverseTrie, int i, vector<string> line); // helper function, inserts a new branch of trie 
void printDFS(node* current, string path); //helper function for print, recursively walks trie and builds path to each node
node root; //root node of trie
};

