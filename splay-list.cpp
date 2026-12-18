#include "splay-list.h"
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
#include <map>
#include <algorithm>
using namespace std;
namespace fs = std::filesystem;
namespace tag = TagLib;


Node* zig(Node* i){
    Node* j = i->left;
    i->left = j->right;
    j->right = i;
    //cout << "zigging " << i->name << " and " << j->name << endl;
    return j;
};

Node* zag(Node* i){
    Node* j = i->right;
    i->right = j->left;
    j->left = i;
    //cout << "zagging " << i->name << " and " << j->name << endl;
    return j;
};

Node* zigzig(Node* i){
    i = zig(i);
    i = zig(i);
    return i;
}

Node* zagzag(Node* i){
    i = zag(i);
    i = zag(i);
    return i;
}

Node* zigzag(Node* i){
    i->left = zag(i->left);
    i = zig(i);
    return i;
}

Node* zagzig(Node* i){
    i->right = zig(i->right);
    i = zag(i);
    return i;
}


Node* splay(Node* r, Node* i, vector<char> dirs){

        if(r == nullptr or r == i or i == nullptr){
            return r;
        }

        int s = dirs.size();
            if(s == 1){
                if(dirs[0] == 'l'){
                    r = zig(r);
                } else {
                    r = zag(r);
                }
            } else if(s == 2){
                if(dirs[0] == 'l'){
                    if(dirs[1] == 'l'){
                        r = zigzig(r);
                    } else {
                        r = zigzag(r);
                    }
                } else {
                    if(dirs[1] == 'l'){
                        r = zagzig(r);
                    } else {
                        r = zagzag(r);
                    }
                }
            } else {
                vector<char> newDirs = {};
                for(size_t x = 1; x < dirs.size(); x++){
                    newDirs.push_back(dirs[x]);
                }
                if(dirs[0] == 'l'){
                    r->left = splay(r->left, i, newDirs);
                } else {
                    r->right = splay(r->right, i, newDirs);
                }
            }
        return r;
    };

Node* splayHelper(Node* r, Node* i, vector<char> dirs){
    for(int x = dirs.size(); x > 0; x -= 2){
        r = splay(r, i, dirs);
        dirs.pop_back();
        if(!dirs.empty()){
            dirs.pop_back();
        }
    }
    return r;
}

tuple<Node*, vector<char>> bsearch(Node* r, Node* i, vector<char> dirs){

    tuple<Node*, vector<char>> group(
        r,
        dirs
    );

    string lowerR = caseSensitivity(r->name);
    string lowerI = caseSensitivity(i->name);
    
    if(r->file.compare(i->file) == 0){
        return group;
    }

    if(lowerR.compare(lowerI) > 0){
        if(r->left != nullptr){
            dirs.push_back('l');
            get<1>(group) = dirs;
            return bsearch(r->left, i, dirs);
        }
        dirs.push_back('l');
        get<1>(group) = dirs;
        r->left = i;
        get<0>(group) = r->left;
        return group;
    }

    if(r->right != nullptr){
        dirs.push_back('r');
        get<1>(group) = dirs;
        return bsearch(r->right, i, dirs);
    }
    dirs.push_back('r');
    get<1>(group) = dirs;
    r->right = i;
    get<0>(group) = r->right;
    return group;

}

tuple<Node*, vector<char>> bsearch(Node* r, string n, vector<char> dirs){

    tuple<Node*, vector<char>> group(
        r,
        dirs
    );

    string lowerR = caseSensitivity(r->name);
    string lowerN = caseSensitivity(n);
    
    if(lowerR.compare(lowerN) == 0){
        return group;
    }

    if(lowerR.compare(lowerN) > 0){
        if(r->left != nullptr){
            dirs.push_back('l');
            get<1>(group) = dirs;
            return bsearch(r->left, n, dirs);
        }
        get<0>(group) = r;
        return group;
    }

    if(r->right != nullptr){
        dirs.push_back('r');
        get<1>(group) = dirs;
        return bsearch(r->right, n, dirs);
    }
    get<0>(group) = r;
    return group;

}

Node* insert(Node* r, string n, string f){
    vector<char> dirs = {};

    if(r == nullptr){
        r = new Node(n, f);
        return r;
    }

    Node* i = new Node(n, f);
    tie(i, dirs) = bsearch(r, i, dirs);
    r = splayHelper(r, i, dirs);

    return r;
}

Node* search(Node* r, string n){
    vector<char> dirs = {};
    Node* i = nullptr;

    tie(i, dirs) = bsearch(r, n, dirs);
    r = splayHelper(r, i, dirs);
    return r;
}

Node* search(Node* r, Node* i){
    vector<char> dirs = {};

    tie(i, dirs) = bsearch(r, i, dirs);
    r = splayHelper(r, i, dirs);
    return r;
}

void preOrder(Node* r){
    if(r == nullptr){
        return;
    }
    cout << r->name << endl;
    preOrder(r->left);
    preOrder(r->right);
}

void inOrder(Node* r){
    if(r == nullptr){
        return;
    }
    inOrder(r->left);
    cout << r->name << endl;
    inOrder(r->right);
}

void postOrder(Node* r){
    if(r == nullptr){
        return;
    }
    postOrder(r->left);
    postOrder(r->right);
    cout << r->name << endl;
}

void printTree(Node* r){
    if(r == nullptr){
        return;
    }
    if(r->left != nullptr){
        cout << r->left->name << " is left child of " << r->name << endl;
    }
    if(r->right != nullptr){
        cout << r->right->name << " is right child of " << r->name << endl;
    }
    printTree(r->left);
    printTree(r->right);
}

void destructAll(Node* r){
    if(r == nullptr){
        return;
    }
    Node* tempL = r->left;
    Node* tempR = r->right;
    delete r;
    if(tempL != nullptr){
        destructAll(tempL);
    }
    if(tempR != nullptr){
        destructAll(tempR);
    }
}

Node* insertFiles(fs::path path, Node* root){
    for(const fs::directory_entry& dir_entry : fs::recursive_directory_iterator(path)){
        if(!dir_entry.is_directory()){
            fs::path current = dir_entry;
            if(current.extension() == ".mp3"){
                string file_str = dir_entry.path();
                TagLib::FileRef file_taglib(file_str.c_str());
                string title = file_taglib.tag()->title().toCString();
                root = insert(root, title, file_str);
                //cout << root->name << endl;
            }
        }
    }
    return root;
}

string caseSensitivity(string title){
    for(int i = 0; i < title.length(); i++){
        title[i] = tolower(title[i]);
    }
    return title;
}

Node* play(Node* r, string s, sf::Music& playhead){
    //Finds and splays node
    Node* n = search(r, s);
    //message
    std::cout << "Now Playing: " << n->name << endl;
    //play song
    if (playhead.openFromFile(n->file)) playhead.play();
    return n;
}

void collectNodesByLevel(Node* root, std::vector<std::vector<Node*>>& levels)
{
    if (root == nullptr)
        return;

    std::vector<Node*> current = {root};

    while (!current.empty())
    {
        levels.push_back(current);

        std::vector<Node*> next;
        for (Node* node : current)
        {
            if (node->left != nullptr)
                next.push_back(node->left);

            if (node->right != nullptr)
                next.push_back(node->right);
        }

        current = std::move(next);
    }
}

void setTrack(Album& album, Node* song)
{
    if (song == nullptr)
        return;

    TagLib::FileRef fileref(song->file.c_str());
    if (fileref.isNull() || fileref.tag() == nullptr)
    {
        album.tracks.push_back(song);
        return;
    }

    int trackNumber = fileref.tag()->track();
    if (trackNumber <= 0)
    {
        album.tracks.push_back(song);
        return;
    }

    const std::size_t index =
        static_cast<std::size_t>(trackNumber - 1);

    if (album.tracks.size() <= index)
        album.tracks.resize(index + 1);

    album.tracks[index] = song;
}

void collectAlbums(Node* node,
                   std::map<std::string, Album>& albums)
{
    if (node == nullptr)
        return;

    collectAlbums(node->left, albums);

    if (!node->album.empty())
    {
        auto [iterator, inserted] =
            albums.try_emplace(node->album, node->album);

        Album& album = iterator->second;
        setTrack(album, node);

        if (album.tracks.size() == 1)
            album.image = node->image;
    }

    collectAlbums(node->right, albums);
}
