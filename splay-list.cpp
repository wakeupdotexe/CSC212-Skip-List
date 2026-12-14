#include "splay-list.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <tuple>
using namespace std;
//using namespace std::filesystem;


Node* zig(Node* i){
    Node* j = i->left;
    i->left = j->right;
    j->right = i;
    cout << "zigging " << i->name << " and " << j->name << endl;
    return j;
};

Node* zag(Node* i){
    Node* j = i->right;
    i->right = j->left;
    j->left = i;
    cout << "zagging " << i->name << " and " << j->name << endl;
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

Node* checkChildren(Node* r, Node* i){
    int comp = r->name.compare(i->name);
    if(comp == 0){
        return r;
    }
    if(comp > 0){
        int childComp = r->left->name.compare(i->name);
        if(childComp == 0){
            r = zig(r);
        } else if(childComp > 0){
            r = zigzig(r);
        } else {
            r = zigzag(r);
        }
    } else {
        int childComp = r->right->name.compare(i->name);
        if(childComp == 0){
            r = zag(r);
        } else if(childComp > 0){
            r = zagzig(r);
        } else {
            r = zagzag(r);
        }
    }
    return r;
}


Node* splay(Node* r, Node* i, vector<char> dirs){

        if(r == nullptr or r == i or i == nullptr){
            return r;
        }

        int s = dirs.size();
        cout << s << endl;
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
                for(int x = 1; x < dirs.size(); x++){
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

tuple<Node*, vector<char>> bsearch(Node* r, string n, vector<char> dirs){

    tuple<Node*, vector<char>> group(
        r,
        dirs
    );
    
    if(r->name.compare(n) == 0){
        return group;
    }

    if(r->name.compare(n) > 0){
        if(r->left != nullptr){
            dirs.push_back('l');
            get<1>(group) = dirs;
            return bsearch(r->left, n, dirs);
        }
        dirs.push_back('l');
        get<1>(group) = dirs;
        r->left = new Node(n);
        get<0>(group) = r->left;
        return group;
    }

    if(r->right != nullptr){
        dirs.push_back('r');
        get<1>(group) = dirs;
        return bsearch(r->right, n, dirs);
    }
    dirs.push_back('r');
    get<1>(group) = dirs;
    r->right = new Node(n);
    get<0>(group) = r->right;
    return group;

}

Node* insert(Node* r, string n){
    cout << "INSERTING " << n << endl;
    vector<char> dirs = {};

    if(r == nullptr){
        r = new Node(n);
        return r;
    }

    Node* i = nullptr;

    cout << "SEARCHING" << endl;
    tie(i, dirs) = bsearch(r, n, dirs);
    cout << "SPLAYING" << endl;
    r = splay(r, i, dirs);
    r = checkChildren(r, i);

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

/** 
int main(){
    string names[] = {
        "Freefall",
        "Love It Here",
        "Don't Fight",
        "Evil Eye",
        "Vacant",
        "Something More",
        "Anita Ride",
        "Spiritseeker",
        "Blood",
        "Patience",
        "Suspended",
        "Reflection"
    };
    Node* root = nullptr;
    for(int i = 0; i < 12; i++){
        root = insert(root, names[i]);
        cout << "ROOT IS " << root->name << endl;
    }
    //inOrder(root);
    printTree(root);
    destructAll(root);
    return 0;
}
*/