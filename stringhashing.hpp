#ifndef STRINGHASHMAP_H
#define STRINGHASHMAP_H

#include "File.hpp"
#include<iostream>
#include<string>
#include<vector>

using namespace std;

#define SIZE 100

class StringNode{
public:
    string fileName;
    File* value;
    StringNode* next;

    StringNode(string k, File* v){
        this->fileName = k;
        this->value = v;
        this->next = nullptr;
    }
};

long long polynomialHash(string &s){
//taking base as 31

    long long res = 0;
    long long pow = 1;

    for(char c:s){
        int temp = int(c);        
        res = (res + temp*pow)%SIZE;
        pow = (pow*31)%SIZE;
    }
    return res%SIZE;
}

class hashMapString{
private:
    StringNode* hashh[SIZE];

    long long find_index(string key){
        return polynomialHash(key);
    }

public:
    hashMapString(){
        for(int i = 0; i<SIZE; i++){
            hashh[i] = nullptr;
        }
    }

    void insert(string &key, File* value){
        int index = find_index(key);
        StringNode* head = hashh[index];

        StringNode* curr = head;

        while(curr){
            if(curr->fileName == key){
                curr->value = value;
                return;
            }
            curr = curr->next;
        }

        StringNode* newNode = new StringNode(key, value);
        newNode->next = head;
        hashh[index] = newNode;
    }

    File* get(string& key){
        // cout << "vin1\n";
        int index = find_index(key);
        StringNode* curr = hashh[index];
        // cout << "ruj1\n";

        while(curr){
            if(curr->fileName == key){
                return curr->value;
            }
            curr = curr->next;
        }
        return nullptr;
    }

    void dlt(string &key){
        int index = find_index(key);
        StringNode* curr = hashh[index];
        StringNode* prev = nullptr;

        while(curr){
            if(curr->fileName == key){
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

    vector<File*> collectFiles(){
        vector<File*> res;
        for(int i = 0; i<SIZE; i++){
            StringNode* curr = hashh[i];
            while(curr){
                res.push_back(curr->value);
                curr = curr->next;
            }
        }
        return res;
    }
};

#endif