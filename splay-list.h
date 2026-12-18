#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <tuple>
#include <cstring>
#include <SFML/Audio.hpp>
#include <taglib/tag.h>
#include <taglib/fileref.h>
#include <cstdlib>
#include <random>
using namespace std;
namespace fs = std::filesystem;
namespace tag = TagLib;

struct Node{
    string name;
    string file;
    string artist;
    string album;
    TagLib::VariantMap image;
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
        auto pictures = fileref.complexProperties("PICTURE");
        if (!pictures.isEmpty())
            image = pictures.front();
    };
};

struct Album{
    string name;
    TagLib::VariantMap image;
    vector<Node*> tracks;
    Album(string n){
        name = n;
    }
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

Node* search(Node* r, Node* i);

Node* insertFiles(fs::path path, Node* root);

Node* insert(Node* r, string n, string f);

void preOrder(Node* r);

void inOrder(Node* r);

void postOrder(Node* r);

void printTree(Node* r);

void destructAll(Node* r);

void setTrack(Album& album, Node* song);

void collectAlbums(Node* node, std::map<std::string, Album>& albums);
