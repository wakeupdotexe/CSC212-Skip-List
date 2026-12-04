//splay list h
#include <iostream>
using namespace std;

struct Node{
    string name;
    Node* left; 
    Node* right;
    Node(string n): name(n), left(nullptr), right(nullptr) {};
};

Node* zig(Node* i);

Node* zag(Node* i);

Node* splay(Node* r, string n);

Node* bsearch(Node* r, string n);

Node* insert(Node* r, string n);

void preOrder(Node* r);

void inOrder(Node* r);

void postOrder(Node* r);

void destructAll(Node* r);
