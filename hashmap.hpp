#ifndef HASHMAP_H
#define HASHMAP_H

#include "VersionTreeNode.hpp"

#define SIZE 100

class Node{
public:
    int id;
    VersionTreeNode* value;
    Node* next;

    Node(int ver_id, VersionTreeNode* v){
        this->id = ver_id;
        this->value = v;
        this->next = nullptr;
    }
};

class hashMap{
private:
    Node* hashh[SIZE];

    int find_index(int key){
        return key%SIZE;
    }

public:
    hashMap(){
        for(int i = 0; i<SIZE; i++){
            hashh[i] = nullptr;
        }
    }

    void insert(int ver_id, VersionTreeNode* value){
        int index = find_index(ver_id);
        Node* head = hashh[index];

        Node* curr = head;
        while(curr){
            if(curr->id == ver_id){
                curr->value = value;
                return;
            }
            curr = curr->next;
        }

        Node* newNode = new Node(ver_id, value);
        newNode->next = head;
        hashh[index] = newNode;
    }

    VersionTreeNode* get(int ver_id){
        int index = find_index(ver_id);
        Node* curr = hashh[index];

        while(curr){
            if(curr->id == ver_id){
                return curr->value;
            }
            curr = curr->next;
        }
        return nullptr;
    }

    void dlt(int ver_id){
        int index = find_index(ver_id);
        Node* curr = hashh[index];
        Node* prev = nullptr;

        while(curr){
            if(curr->id == ver_id){
                if(prev){
                    prev->next = curr->next;
                }
                else{
                    hashh[index] = curr->next;
                }
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }
};

#endif