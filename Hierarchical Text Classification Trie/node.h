#pragma once
#include <string>
#include <vector>
using namespace std;


class node {

public: 
node(); 
void setParent(node* address); //set address of parent of node
void isTerminal(bool state); //set state of node (terminal or not terminal)
string getCategory(); //return category/string belonging to node
void changeCategory(string newCategory); //change category of node 
vector <node*>& checkChildren(); //return original children vector of node 
bool getTerminal(); //check state of node (terminal or not terminal)
node* getParent(); //grab parent address of node 

private:
vector <node*> children; // vector containing address of all children of node
bool terminal = false; // is false if not terminal, true if terminal 
node* parent = nullptr; //originally initialize parent address as nullptr
string category; //declare category

};