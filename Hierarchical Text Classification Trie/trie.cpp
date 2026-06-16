#include "trie.h"
#include <fstream>


//constructor, set root of trie to not be terminal, and give it no parent
trie::trie() {
    root.isTerminal(false);
    root.setParent(nullptr); 
}

//destructor, for each child of root, call clearDFS to recursively delete subtree below child
trie::~trie() {

    vector<node*>& children = root.checkChildren();

    for (int i = 0; i < children.size(); i++) {
        clearDFS(children[i]);
    }
//clear children so there are no dangling pointers
    children.clear();
}

//function corresponding to INSERT input
void trie::insert(vector<string> line) {

    // if first ever insertion, call insertNewBranch to create a new path
    if (root.checkChildren().size() == 0) {
        insertNewBranch(&root, 0, line);
        cout << "success" << endl;
        return;
    }
    //If nodes are already present, start walking from root
  node* current = &root;
  
    for (int i=0; i < line.size(); i++) {
  //check to see if current node has children matching word in vector
        node* child = findChildren(current, line[i]);
        //if classification does not exist, call insertNewBranch to create new path
        if (child == nullptr) { 
            insertNewBranch(current, i, line);
            cout << "success" << endl;
            return;
        }
        //else move down trie and keep checking
         current = child;
    }

//if current (final node in path) is terminal, classification already exists, print failure
if (current->getTerminal()) {
    cout << "failure" << endl;
    return;
}
//otherwise set final node in path to be a terminal (createing a classification), print success and increment size of trie
current->isTerminal(true);
trieSize++;
cout << "success" << endl;
}

//try to find if a child node of parent has the same category string as child
node* trie::findChildren(node* parent, string child) {

    //iterate through all children of parent and check if their category string matches child
    for (int i = 0; i <parent->checkChildren().size(); i++) {
        if ((parent->checkChildren()[i]->getCategory()) == child) {
            //return address of child node if there is a match
            return parent->checkChildren()[i];
        }
    }
    //if child does not match children of node, return nullptr
    return nullptr;
}

//function to build a new chain of nodes (new path in trie)
void trie::insertNewBranch(node* traverseTrie, int i, vector<string> line) {
    //traverseTrie is where to start attaching new nodes
    // i is index line to start creating new labels in tree

    //for each remaining label, allocate a new node, set that nodes category to string in line vector
    //point the node to its parent, and add it to the parent's children vector 
    //move traverseTrie forward until it points to the last node created 
    for (int index = i; index <line.size(); index++) {
        node* newNode = new node();
        newNode->changeCategory(line[index]);
        newNode->setParent(traverseTrie);
        traverseTrie->checkChildren().push_back(newNode);
        traverseTrie = newNode;
        
    }
    //set last node created to be terminal
    traverseTrie->isTerminal(true);
    //increment size of trie 
    trieSize++;
}


//function to erase classification inputted by user
void trie::erase(vector<string> line) {
//set current node as root
    node* current = &root;

    //walk down trie and check if classification exists 
    for (int i = 0; i < line.size(); i++) {
        node* child = findChildren(current, line[i]);
        if (child == nullptr) {
            cout << "failure" << endl;
            return;
        }
        current = child;
    }
//if the final node after the path for line is walked isn't a terminal, classification doesn't exist so can't be erased
    if (current->getTerminal() == false) {
        cout << "failure" << endl;
        return;
    }

//if final node was terminal, unmark it and decrease size of trie
    current->isTerminal(false);
    trieSize--;

    //walk up trie, until root, delete nodes that are pointless (non-terminal and has no children)
    while (current != &root) {
        //check if node is terminal or and has children, as those cannot be deleted
        if (current->getTerminal() == true) {
            break;
        }

        if (current->checkChildren().size() != 0) {
            break;
        }
        //go up one level and get parent node's children vector
        node* parent = current->getParent();

        vector<node*>& siblings = parent->checkChildren();
        //loop through siblings to find pointer to current, erase from vector 
        for (int i = 0; i < siblings.size(); i++) {
            if (siblings[i] == current) {
                siblings.erase(siblings.begin() + i);
                break;
            }
        }

        delete current;
        //move up trie and repeat
        current = parent;
    }

    cout << "success" << endl;
}
//function to load file inputted by user into trie 
void trie::load(string filename) {

    //open file, read line by line 
    ifstream input(filename);

    string line;

    while (getline(input, line)) {

        if (line.size() == 0) {
            continue;
        }
//split lines by commas, place words into labels vector 
        istringstream stream(line);
        string label;
        vector<string> labels;

        while (getline(stream, label, ',')) {
            labels.push_back(label);
        }

        if (labels.size() == 0) {
            continue;
        }
//set current node to root
        node* current = &root;
        bool createdNew = false;
//go through trie from root and check to see if children match path of classification
        for (int i = 0; i < labels.size(); i++) {
            node* child = findChildren(current, labels[i]);
            //if there is a new path, call insertNewBranch to insert it 
            if (child == nullptr) {
                insertNewBranch(current, i, labels);
                createdNew = true;
                break;
            }
            //move down trie and repeat
            current = child;
        }
        //if we created a new path just continue 
        if (createdNew == true) {
            continue;
        }
        //if current (last node) is already a terminal continue 
        if (current->getTerminal()) {
            continue;
        }
        //otherwise set last node to be a terminal
        current->isTerminal(true);
        //increment count for size of trie
        trieSize++;
    }

    cout << "success" << endl;
}

//function to classify user input using llm
void trie::classify(string input) {

    //if root has no children, print blank line 
    if (root.checkChildren().size() == 0) {
        cout << endl;
        return;
    }
//set current node to root
    node* current = &root;
//establish string of labels chosen so far and last path that ended at a terminal node while walking down 
    string current_path = "";
    string best_terminal_path = "";


    while (true) {

        vector<node*>& children = current->checkChildren();
//if there are no children left, break the loop
        if (children.size() == 0) {
            break;
        }

        string candidate_labels = "";
        //loop through and construct string that will be passed through llm 
        for (int i = 0; i < children.size(); i++) {
            if (i > 0) {
                candidate_labels = candidate_labels + ",";
            }

            candidate_labels = candidate_labels + children[i]->getCategory();
        }
        //pass string through llm and return chosen label
        string chosen_label = labelText(input, candidate_labels);
       
        //find which child has the chosen label
        node* chosen_child = nullptr;

        for (int i = 0; i < children.size(); i++) {
            if (children[i]->getCategory() == chosen_label) {
                chosen_child = children[i];
                break;
            }
        }
        //if no child exits/corresponds, break loop
        if (chosen_child == nullptr) {
            break;
        }
        //build new path string 
        if (current_path.size() > 0) {
            current_path = current_path + ",";
        }
        current_path = current_path + chosen_child->getCategory();
        //move down one level of tree
        current = chosen_child;
        //if current node is terminal, save it as new best path and continue
        if (current->getTerminal()) {
            best_terminal_path = current_path;
        }
    }

    cout << best_terminal_path << endl;
}

//function associated with PRINT user input 
void trie::print() {

// check if trie is empty 
    if (trieSize == 0) {
        cout << "trie is empty" << endl;
        return;
    }
//create path string, call printDFS with first node as root to print trie classifications
    string path = "";
    printDFS(&root, path);
    cout << endl;
}


void trie::printDFS(node* current, string path) {

    //grab children vector of current node
    vector<node*>& children = current->checkChildren();

    //loop through each direct child of current
    for (int i = 0; i < children.size(); i++) {
//store path from root to specific child
        string new_path;
        //on first call, since path is empty, place label without comma
        if (path.size() == 0) {
            new_path = children[i]->getCategory();
        } else {
            //now include comma as path is no longer empty
            new_path = path + "," + children[i]->getCategory();
        }

        // Only print leaf terminals (most specific/complete classifications)
        if (children[i]->getTerminal() && children[i]->checkChildren().size() == 0) {
            cout << new_path << "_";
        }
        //go down a level, do same thing for next child
        printDFS(children[i], new_path);
    }
}

//function corresponding to user SIZE input, print size of trie 
void trie::size() {
    cout << "number of classifications is " << trieSize << endl;
}

void trie::clear() {

    vector<node*>& children = root.checkChildren();
//loop over all children of root and call clearDFS
    for (int i = 0; i < children.size(); i++) {
        clearDFS(children[i]);
    }
//remove all child pointers stored inside children of root node
    children.clear();
    //just in case root is ever marked as a terminal, return it to its proper state of not being a terminal
    root.isTerminal(false);
    //reset size of trie
    trieSize = 0;

    cout << "success" << endl;
}


void trie::clearDFS(node* current) {

    vector<node*>& children = current->checkChildren();
    //delete all children of current, then delete current node (recursively call clearDFS)
    for (int i = 0; i < children.size(); i++) {
        clearDFS(children[i]);
    }
    
    delete current;
}

//function corresponding to EMPTY input 
void trie::empty() {
//if trie size is 0 then trie is empty
    if (trieSize == 0) {
        cout << "empty 1" << endl;
    } else {
        //otherwise trie is not empty
        cout << "empty 0" << endl;
    }
}