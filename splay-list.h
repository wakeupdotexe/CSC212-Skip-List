//splay list h
#include <iostream>
#include <tuple>
#include <taglib/tag.h>
#include <taglib/fileref.h>
#include <SFML/Audio.hpp>
using namespace std;

struct Node{
    string name;
    string file;
    string artist;
    string album;
    Node* left; 
    Node* right;
    Node(string n, string f){
        name = n;
        file = f;
        left = nullptr;
        right = nullptr;
        TagLib::FileRef fileref(file.c_str());
        album = fileref.tag()->album().toCString();
        artist = fileref.tag()->artist().toCString();
    };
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

string caseSensitivity(string title);

Node* search(Node* r, string n);

Node* insert(Node* r, string n, string f);

void preOrder(Node* r);

void inOrder(Node* r);

void postOrder(Node* r);

void printTree(Node* r);

void destructAll(Node* r);
