// src/memory/memory_index.cpp — YOU IMPLEMENT. Spec §4.3.

#include "memory/memory_index.h"
#include <vector>



MemoryIndex::~MemoryIndex() {
    clear();
}

bool MemoryIndex::insert(MemoryRecord rec) {
    Node*n=root_;
    Node*parent=nullptr;

    while(n!=nullptr){
        parent=n;
        
        if(rec.id==n->rec.id){
            return false;
        }
        else if(rec.id<n->rec.id){
            n=n->left;
        }
        else{
            n=n->right;
        }
    }
    
    Node* newNode = new Node{rec, nullptr,nullptr};

        if(parent == nullptr){
            root_=newNode;
        }
        else if(rec.id < parent->rec.id){
            parent->left=newNode;
        }
        else{
            parent->right=newNode;
        }

    count_++;
    return true;

    }


const MemoryRecord* MemoryIndex::find(std::uint64_t id) const {
    const Node* n = root_;

    while(n!=nullptr){
        if(id==n->rec.id){
            return &n->rec;
        }
        else if(id < n->rec.id){
            n=n->left;
        }
        else{
            n=n->right;
        }
    }
    return nullptr;
}

bool MemoryIndex::remove(std::uint64_t id) {
    Node* n = root_;
    Node* parent = nullptr;

    //find the node to remove

    while(n != nullptr && n->rec.id != id){
        parent = n;

        if(id < n->rec.id){
            n = n->left;
        }
        else{
            n = n->right;
        }
    }

    if(n == nullptr){
        return false;
    }

    //two children

    if(n->left != nullptr && n->right != nullptr){
        Node* successor = n->right;
        parent= n;

        while(successor->left != nullptr){
            parent = successor;
            successor = successor->left;
        }

        n->rec = successor->rec;
        n=successor;
    }

    //one child or no children
    Node* child = nullptr;

    if(n->left != nullptr){
        child = n->left;
    }
    else{
        child = n->right;
    }

    if(parent == nullptr){
        root_ = child;
    }
    else if(parent->left == n){
        parent->left = child;
    }
    else{
        parent->right = child;
    }

    delete n;
    count_--;

    return true;
}

std::size_t MemoryIndex::size() const noexcept { return count_; }

std::size_t MemoryIndex::height_of(const Node*n){
    if(n==nullptr){
        return 0;
    }

    std::size_t left = height_of(n->left);
    std::size_t right = height_of(n->right);

    if(left>right){
        return left+1;
    }
    else{
        return right+1;
    }
}//adding the helper function for no additonal libraries needed and reuse for height()

std::size_t MemoryIndex::height() const {
    return height_of(root_);
}

void MemoryIndex::for_each_in_order(const std::function<void(const MemoryRecord&)>& fn) const {
    
    std::vector<const Node*> stack;
    const Node* n = root_;

    while(n != nullptr || !stack.empty()){
        
        while(n != nullptr){
            stack.push_back(n);
            n = n->left;
        }

        n = stack.back();
        stack.pop_back();

        fn(n->rec);

        n=n->right;
    }
}//decided to just use the vectors as a stack and not create a new helper function

void MemoryIndex::destroy(Node*n){
    if(n==nullptr){
        return;
    }

    destroy(n->left);
    destroy(n->right);

    delete n;
}

void MemoryIndex::clear() {
    destroy(root_);
    root_=nullptr;
    count_=0;
}
