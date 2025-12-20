#ifndef HEAP_H
#define HEAP_H

#include<iostream>
#include<vector>
#include "File.hpp"

using namespace std;

class Heap{
    vector<File*> arr;
    string command;

    bool compare(File* a, File* b){
        if(command == "RECENT_FILES"){
            if(a->last_modified == b->last_modified){
                return a->operation_id < b->operation_id;
            }
            else{
                return a->last_modified > b->last_modified;
            }
        }
        else{
            if(a->total_versions == b->total_versions){
                return a->operation_id < b->operation_id;
            }
            else{
                return a->total_versions > b->total_versions;
            }
        }
    }

    void heapify(int n, int i){
        int largest = i;
        int left = 2*i+1;
        int right = 2*i+2;

        if(left<n && compare(arr[left], arr[largest])){
            largest = left;
        }
        if(right<n && compare(arr[right], arr[largest])){
            largest = right;
        }

        if(largest != i){
            swap(arr[i], arr[largest]);
            heapify(n, largest);
        }
    }

public:
    Heap(string command){
        this->command = command;
    }

    void insert(File* f){
        arr.push_back(f);
        int n = arr.size();

        for(int i = n/2-1; i>=0; i--){
            heapify(n, i);
        }
    }

    File* get(){
        if(arr.empty()){
            return nullptr;
        }
        else{
            int n = arr.size();
            File* curr = arr[0];
            arr[0] = arr[n-1];
            arr.pop_back();
            heapify(n-1, 0);
            return curr;
        }
    }

};

#endif
