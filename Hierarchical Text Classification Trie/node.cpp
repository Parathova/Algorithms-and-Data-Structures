#include "ece250_socket.h"
#include "node.h"
#include <iostream>
#include <sstream> 
#include <string> 
#include <vector> 
using namespace std;

//constructor
node::node () { 
    
}
//set terminal to state
void node::isTerminal(bool state) {
terminal = state;
    
}
//set parent address to address
void node::setParent(node* address) {
    parent = address;
}
//return if node is terminal or not
bool node::getTerminal() {
    return terminal;
}
//function to return original children vector of class 
vector<node*>& node::checkChildren() {
    return children; 
}
//function to return address of parent of node
node* node::getParent(){
return parent; 
}
//return category/string of node
string node::getCategory() {
 return category;
}
//function to change the string of the node
void node::changeCategory(string newCategory) {
    category = newCategory; 
}