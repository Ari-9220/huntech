//
// Created by gil7s on 15/01/2026.
//

#ifndef HASH_MAP_H
#define HASH_MAP_H
#include <memory>
#include <cmath>
template <class T>
struct item_node {
    int original_key;
    std::shared_ptr<T> data;
    item_node* next;

    item_node(int key, T data): original_key(key), data(std::make_shared<T>(data)), next{nullptr}{}
    ~item_node() = default;
};

template <class T>
class Hash_Map {
    item_node<T>** items;
    int capacity, current_items;
    static constexpr double a = 0.6180339887498948482;//(sqrt(5)-1))/2  constant for the hash function
    int hash(int key) {
        double t = (double)key * a;
        double fraction = t - std::floor(t);
        t = fraction * capacity;
        return (int)t % capacity;
    }

    void insert_for_expand(int key, T data) {
        int index = hash(key);
        item_node<T>* new_node = new item_node<T>{key, data};
        new_node->next = items[index];
        items[index] = new_node;
    }

    void expand_array() {
        item_node<T>** old_array = items;
        capacity *= 2;
        items = new item_node<T>*[capacity]{nullptr};

        for (int i=0; i<capacity/2; i++) {
            item_node<T>* curr = old_array[i];
            while (curr != nullptr) {
                insert_for_expand(curr->original_key, *curr->data);
                curr = curr->next;
            }
        }
        for (int i = 0; i < capacity/2; i++) {
            delete_list(old_array[i]);
        }
        delete[] old_array;
    }

    void delete_list(item_node<T>* head) {
        while (head != nullptr) {
            item_node<T>* next = head->next;
            delete head;
            head = next;
        }
    }
public:
    Hash_Map(): items{new item_node<T>*[4]{nullptr}}, capacity(4), current_items(0){}
    ~Hash_Map() {
        for (int i = 0; i < capacity; i++) {
            delete_list(items[i]);
        }
        delete[] items;
    }

    void insert(int key, T data) {

        int index = hash(key);
        auto new_node = new item_node<T>{key, data};
        if (items[index] == nullptr) {
            current_items++;
            items[index] = new_node;
            if (current_items >= capacity) {
                expand_array();
            }
            return;
        }
        item_node<T>* curr = items[index];

        if (curr->original_key == key) {//head of list has the same key
            new_node->next = curr->next;
            auto *to_delete = curr;
            to_delete->next = nullptr;
            items[index] = new_node;
            delete to_delete;
            return;
        }
        while (curr->next != nullptr && curr->next->original_key != key) curr=curr->next;
        if (curr->next == nullptr) {//reached the end
            current_items++;
            curr->next = new_node;
            if (current_items >= capacity) {
                expand_array();
            }
            return;
        }
        if (curr->next->original_key == key) {//replace the node
            auto *to_delete = curr->next;
            new_node->next = curr->next->next;
            curr->next = new_node;
            to_delete->next = nullptr;//so it doesnt delete the next nodes
            delete to_delete;
        }


    }

    std::shared_ptr<T> search(int key) {
        int index = hash(key);
        item_node<T>* curr_node = items[index];
        while (curr_node != nullptr) {
            if (curr_node->original_key == key) return curr_node->data;
            curr_node = curr_node->next;
        }
        return nullptr;
    }

};
#endif //HASH_MAP_H
