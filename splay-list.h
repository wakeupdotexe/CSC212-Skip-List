//splay list h
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

struct Node{
    string name;
    string file;
    Node* left; 
    Node* right;
    Node(string n, string f): name(n), file(f), left(nullptr), right(nullptr) {};
};

Node* zig(Node* i);

Node* zag(Node* i);

Node* zigzig(Node* i);

Node* zigzag(Node* i);

Node* zagzig(Node* i);

Node* zagzag(Node* i);

Node* splay(Node* r, Node* n, vector<char> dirs);

Node* splayHelper(Node* r, Node* n, vector<char> dirs);

tuple<Node*, vector<char>> bsearch(Node* r, Node* i, vector<char> dirs);

tuple<Node*, vector<char>> bsearch(Node* r, string n, vector<char> dirs);

Node* search(Node* r, string n);

Node* insert(Node* r, string n, string f);

void preOrder(Node* r);

void inOrder(Node* r);

void postOrder(Node* r);

void printTree(Node* r);

void destructAll(Node* r);
