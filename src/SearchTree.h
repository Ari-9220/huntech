
#ifndef SEARCHTREE_H
#define SEARCHTREE_H
#include <iostream>
#include <memory>
#define ZEROBF 0
#define TWOBF 2

template <class Key, class T>
class SearchTree;

template <class Key, class T>
class AVLTree;

template<class Key, class T>
class Node {
    Key key;
    int height;
    int size;
    std::shared_ptr<T> data;
    Node* left_child;
    Node* right_child;
    friend SearchTree<Key,T>;
    friend AVLTree<Key, T>;

    Node(const Key& k, const T& data):key(k), height(0), size(1), data(std::make_shared<T>(data)), left_child(nullptr), right_child(nullptr){}

    ~Node() = default;
};

template <class Key, class T>
class SearchTree {
protected:
    Node<Key,T>* head;

    virtual Node<Key,T>* insert(const Key& k, const T& data, Node<Key,T>* current) {
        if (current==nullptr) {
            return new Node<Key,T>(k,data);
        }
        if (k < current->key) {//go left
            current->left_child = insert(k,data, current->left_child);
        } else if (k > current->key) {
            //go right
            current->right_child = insert(k,data, current->right_child);
        }
        return current;
    }

    virtual Node<Key,T>* remove(const Key& k, Node<Key,T>* current) {
        if (current == nullptr) return nullptr;//k not in the tree
        if (k < current->key) {//go left
            current->left_child = remove(k, current->left_child);
        }
        else if (k > current->key) {//go right
            current->right_child = remove(k, current->right_child);
        }

        else {//current is the node to be deleted
            if (current->left_child == nullptr) {//only right child or no children
                Node<Key,T>* temp = current->right_child;
                delete current;
                return temp;
            }
            if (current->right_child == nullptr) {//only left child
                Node<Key,T>* temp = current->left_child;
                delete current;
                return temp;
            }
            //node has both children
            Node<Key,T>* replacement = current->right_child;
            while (replacement->left_child!= nullptr) {
                replacement = replacement->left_child;
            }//found the next node inorder
            current->data = replacement->data;
            current->key = replacement->key;//replace values
            current->right_child = remove(replacement->key,current->right_child);//remove the extra node

        }
        return current;
    }

    void deleteTree(Node<Key,T>* current) {
        if (current == nullptr) return;
        deleteTree(current->left_child);
        deleteTree(current->right_child);
        delete(current);
    }

    virtual Node<Key,T>* find(const Key& k, Node<Key,T>* current) {
        if (current == nullptr) return nullptr;//doesnt exist
        if (k < current->key) return find(k, current->left_child);//go left
        if (current->key < k) return find(k, current->right_child);//go right
        return current;//found
    }

public:
    SearchTree(): head(nullptr){}

    virtual ~SearchTree() {
        deleteTree(head);
    }

    SearchTree(const SearchTree&) = delete;

    SearchTree& operator=(const SearchTree&) = delete;

    virtual void insert(const Key& k, const T& data) {
        head = insert(k ,data, head);
    }

    virtual void remove(const Key& k) {
        head = remove(k, head);

    }


    virtual std::shared_ptr<T> find(const Key& k) {
        Node<Key,T>* result = find(k, head);
        if (result==nullptr) {
            return nullptr;
        }
        return result->data;

    }
    virtual bool isEmpty() const {
        return head == nullptr;
    }
};

template <class Key, class T>
class AVLTree : public SearchTree<Key, T>{
    int getHeight (Node<Key, T>* current) {
        return current == nullptr ? -1 : current->height;
    }
    int getSize (Node<Key, T>* current) {
        return current == nullptr ? 0 : current->size;
    }
    int getBF(Node<Key, T>* current) {
        if(current == nullptr) {
            return 0;
        }
        return getHeight(current->left_child) - getHeight(current->right_child);
    }
    void updateHeight(Node<Key, T>* node) {
        if (node == nullptr) {
            return;
        }
        int leftHeight = (node->left_child != nullptr) ? node->left_child->height : -1;
        int rightHeight = (node->right_child != nullptr) ? node->right_child->height : -1 ;
        node->height = (leftHeight >= rightHeight) ? leftHeight + 1 : rightHeight + 1;
    }
    void updateSize(Node<Key, T>* node) {
        if (node == nullptr) {
            return;
        }
        int leftSize = (node->left_child != nullptr) ? node->left_child->size : 0;
        int rightSize = (node->right_child != nullptr) ? node->right_child->size : 0 ;
        node->size = leftSize + rightSize + 1;
    }
    Node<Key, T>* select(Node<Key, T>* current, int index) {
        if(current == nullptr || index > current->size) {
            return nullptr;
        }
        int left_s = getSize(current->left_child);
        if(index == left_s + 1) {
            return current;
        }
        if(index < left_s + 1) {
            return select(current->left_child, index);
        }
        return select(current->right_child, index - (left_s + 1));
    }
    Node<Key,T>* rotateRR(Node<Key,T>* current) {
        Node<Key, T>* temp =  current->right_child;
        current->right_child = temp->left_child;
        temp->left_child = current;
        updateHeight(current);
        updateSize(current);
        updateHeight(temp);
        updateSize(temp);
        return temp;
    }
    Node<Key,T>* rotateLL(Node<Key,T>* current) {
        Node<Key, T>* temp =  current->left_child;
        current->left_child = temp->right_child;
        temp->right_child = current;
        updateHeight(current);
        updateSize(current);
        updateHeight(temp);
        updateSize(temp);
        return temp;
    }
    Node<Key,T>* rotateRL(Node<Key,T>* current) {
        current->right_child = rotateLL(current->right_child);
        return rotateRR(current);
    }
    Node<Key,T>* rotateLR(Node<Key,T>* current) {
        current->left_child = rotateRR(current->left_child);
        return rotateLL(current);
    }
    Node<Key,T>* insert(const Key& k, const T& data, Node<Key,T>* current) override {
        if (current == nullptr) {
            return new Node<Key,T>(k,data);
        }
        if (k < current->key) {//go left
            current->left_child = insert(k,data, current->left_child);
        } else if (k > current->key) {
            //go right
            current->right_child = insert(k,data, current->right_child);
        }
        updateHeight(current);
        updateSize(current);
        if (getBF(current) == TWOBF) {
            return getBF(current->left_child) >= ZEROBF ? rotateLL(current) : rotateLR(current);
        }
        if (getBF(current) == -TWOBF) {
            return getBF(current->right_child) <= ZEROBF ? rotateRR(current) : rotateRL(current);
        }
        return current;
    }
    Node<Key,T>* remove(const Key& k, Node<Key,T>* current) override {
        if (current == nullptr) return nullptr;//k not in the tree
        if (k < current->key) {//go left
            current->left_child = remove(k, current->left_child);
        }
        else if (k > current->key) {//go right
            current->right_child = remove(k, current->right_child);
        }
        else {
            //current is the node to be deleted
            if (current->left_child == nullptr) {//only right child or no children
                Node<Key,T>* temp = current->right_child;
                delete current;
                return temp;
            }
            if (current->right_child == nullptr) {//only left child
                Node<Key,T>* temp = current->left_child;
                delete current;
                return temp;
            }
            //node has both children
            Node<Key,T>* replacement = current->right_child;
            while (replacement->left_child!= nullptr) {
                replacement = replacement->left_child;
            }//found the next node inorder
            current->data = replacement->data;
            current->key = replacement->key;//replace values
            current->right_child = remove(replacement->key,current->right_child);//remove the extra node
        }
        updateHeight(current);
        updateSize(current);
        if (getBF(current) == TWOBF) {
            return getBF(current->left_child) >= ZEROBF ? rotateLL(current) : rotateLR(current);
        }
        if (getBF(current) == -TWOBF) {
            return getBF(current->right_child) <= ZEROBF ? rotateRR(current) : rotateRL(current);
        }
        return current;
    }
public:
    void insert(const Key& k, const T& data) override{
        this->head = insert(k ,data, this->head);
    }

    void remove(const Key& k) override {
        this->head = remove(k, this->head);
    }
    std::shared_ptr<T> get_ith_data(int index) {
        Node<Key, T>* temp = select(this->head, index);
        return temp == nullptr ? nullptr : temp->data;
    }
};



#endif //SEARCHTREE_H
