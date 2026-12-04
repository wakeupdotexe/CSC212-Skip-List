#include "splay-list.h"
#include <iostream>
#include <string>
using namespace std;


Node* zig(Node* i){
    cout << "ZIGGING " << i->data << endl;
    Node* j = i->left;
    if(j == nullptr){
        return i;
    }
    i->left = j->right;
    j->right = i;
    return j;
};

Node* zag(Node* i){
    cout << "ZAGGING " << i->data << endl;
    Node* j = i->right;
    if(j == nullptr){
        return i;
    }
    i->right = j->left;
    j->left = i;
    return j;
};

Node* splay(Node* r, int d){
    //need to rewrite

    if(r == nullptr or r->data == d){
        return r;
    }

    if(r->data > d){
        if(r->left == nullptr){
            return r;
        }
        if(r->left->data > d){
            r->left->left = splay(r->left->left, d);
            r = zig(r);
        } else if(r->left->data < d){
            r->left->right = splay(r->left->right, d);
            if(r->left->right != nullptr){
                r->left = zag(r->left);
            }
        }
        if(r->left == nullptr){
            return r;
        }
        cout << "line 48" << endl;
        return zig(r);
    }

    if(r->right == nullptr){
        cout << "line 53" << endl;
        return r;
    }
    if(r->right->data > d){
        r->right->left = splay(r->right->left, d);
        if(r->right->left != nullptr){
            r->right = zig(r->right);
        }
    } else if(r->right->data < d){
        r->right->right = splay(r->right->right, d);
        r = zag(r);
    }
    if(r->right == nullptr){
        cout << "line 66" << endl;
        return r;
    }
    cout << "line 69" << endl;
    return zig(r);

};

Node* bsearch(Node* r, int d){
    
    if(r->data == d){
        return r;
    }

    if(r->data > d){
        if(r->left != nullptr){
            return bsearch(r->left, d);
        }
        r->left = new Node(d);
        return r->left;
    }

    if(r->right != nullptr){
        return bsearch(r->right, d);
    }
    r->right = new Node(d);
    return r->right;

}

Node* insert(Node* r, int d){
    if(r == nullptr){
        r = new Node(d);
        return r;
    }

    cout << "BINARY SEARCHING" << endl;
    bsearch(r, d);
    cout << "SPLAYING" << endl;
    return splay(r, d);
}

void preOrder(Node* r){
    if(r == nullptr){
        return;
    }
    cout << r->data << endl;
    preOrder(r->left);
    preOrder(r->right);
}

void inOrder(Node* r){
    if(r == nullptr){
        return;
    }
    inOrder(r->left);
    cout << r->data << endl;
    inOrder(r->right);
}

void postOrder(Node* r){
    if(r == nullptr){
        return;
    }
    postOrder(r->left);
    postOrder(r->right);
    cout << r->data << endl;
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
    int nums[] = {78, 36, 127, -16, 67, 109, -22, -6, 59, 126, -44, -5, 52, 3};
    Node* root = nullptr;
    for(int i = 0; i < 14; i++){
        cout << "INSERTING VALUE " << nums[i] << endl;
        root = insert(root, nums[i]);
    }
    cout << "PREORDER:" << endl;
    preOrder(root);
    cout << "INORDER:" << endl;
    inOrder(root);
    cout << "POSTORDER:" << endl;
    postOrder(root);
    destructAll(root);
    return 0;
}
