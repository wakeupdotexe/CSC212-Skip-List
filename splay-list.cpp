#include "splay-list.h"
#include <iostream>
#include <string>
using namespace std;


Node* zig(Node* i){
    Node* j = i->left;
    i->left = j->right;
    j->right = i;
    return j;
};

Node* zag(Node* i){
    Node* j = i->right;
    i->right = j->left;
    j->left = i;
    return j;
};

Node* splay(Node* r, Node* i){
    //need to rewrite

    if(r == nullptr){
        return r;
    }

    if(r->name.compare(i->name) > 0){
        if(r->left == nullptr){
            return r;
        }
        if(r->left->name.compare(i->name) > 0){
            r->left->left = splay(r->left->left, i);
            r = zig(r);
        } else if(r->left->name.compare(i->name) < 0){
            r->left->right = splay(r->left->right, i);
            if(r->left->right != nullptr){
                r->left = zag(r->left);
            }
        }
        if(r->left == nullptr){
            return r;
        }
        return zig(r);
    } 
         if(r->right == nullptr){
            return r;
        }
        if(r->right->name.compare(i->name) > 0){
            r->right->left = splay(r->right->left, i);
            if(r->right->left != nullptr){
                r->right = zig(r->right);
            }
        } else if(r->right->name.compare(i->name) < 0){
            r->right->right = splay(r->right->right, i);
            r = zag(r);
        }
        if(r->right == nullptr){
            return r;
        }
        return zag(r);
};

Node* bsearch(Node* r, string n){
    
    if(r->name.compare(n) == 0){
        return r;
    }

    if(r->name.compare(n) > 0){
        if(r->left != nullptr){
            return bsearch(r->left, n);
        }
        r->left = new Node(n);
        return r->left;
    }

    if(r->right != nullptr){
        return bsearch(r->right, n);
    }
    r->right = new Node(n);
    return r->right;

}

Node* insert(Node* r, string n){
    if(r == nullptr){
        r = new Node(n);
        return r;
    }

    Node* i = bsearch(r, n);
    r = splay(r, i);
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

int main(){
    string names[] = {
        "Tulsa '67",
        "Grease Got A Hold",
        "Runs In The Family",
        "Great Expectations",
        "Friday At The Drive-In",
        "I Could Talk To You All Night",
        "Runs In The Family [Reprise]",
        "Far Away From Tulsa",
        "Run Run Brother",
        "Justice For Tulsa",
        "Death's At My Door",
        "Throwing In The Towel",
        "Soda's Letter",
        "Hoods Turned Heroes",
        "Hopeless War",
        "Trouble",
        "Little Brother",
        "Stay Gold",
        "Finale"
    };
    Node* root = nullptr;
    for(int i = 0; i < 19; i++){
        root = insert(root, names[i]);
    }
    inOrder(root);
    destructAll(root);
    return 0;
}
