#include <iostream>
#include <tuple>
#include <SFML/Audio.hpp>
using namespace std;

struct Node{
    string name;
    sf::Music song;
    Node* left; 
    Node* right;
    Node(string n, string s): name(n), song(s), left(nullptr), right(nullptr) {};
};

Node* zig(Node* i);

Node* zag(Node* i);

Node* zigzig(Node* i);

Node* zigzag(Node* i);

Node* zagzig(Node* i);

Node* zagzag(Node* i);

Node* splay(Node* r, Node* n, vector<char> dirs);

Node* splayHelper(Node* r, Node* n, vector<char> dirs);

tuple<Node*, vector<char>> bsearch(Node* r, string n, vector<char> dirs);

Node* insert(Node* r, string n);

void preOrder(Node* r);

void inOrder(Node* r);

void postOrder(Node* r);

void printTree(Node* r);

void destructAll(Node* r);
