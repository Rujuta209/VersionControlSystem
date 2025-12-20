#ifndef FILE_H
#define FILE_H

#include "VersionTreeNode.hpp"
#include "hashmap.hpp"
#include<iostream>
#include<string>
#include<ctime>

using namespace std;

class File{
private:

    void GetSnapshot(VersionTreeNode* curr, int depth = 0){
        if(!curr){
            return;
        }
        else{
            string indent(depth*4, ' ');
            if(curr->snapshot_timestamp != 0){
                cout << indent << "Version_ID: " << curr->version_id << endl;
                cout << indent << curr->message << endl;
                cout << indent << ctime(&(curr->snapshot_timestamp));
            }

            for(auto child: curr->children){
                GetSnapshot(child, depth+1);
            }
        }
    }

    static long long count;


public:
    string FileName;
    VersionTreeNode* root;
    VersionTreeNode* active_version;
    hashMap version_map;
    int total_versions;
    time_t last_modified;
    long long operation_id;

    File(string file_name){
        this->FileName = file_name;
        this->root = new VersionTreeNode(0, "", "New File", nullptr);
        this->active_version = root;
        version_map.insert(0, root);
        total_versions = 1;
        last_modified = time(nullptr);
        operation_id = count++;

        root->message = "Initial snapshot";
        root->snapshot_timestamp = time(nullptr);

    }

    string read(){
        return active_version->content;
    }

    void insert(string content){
        if(active_version->snapshot_timestamp != 0){
            int new_ver_id = total_versions;
            total_versions++;
            operation_id = count++;
            VersionTreeNode* newNode = 
            new VersionTreeNode(new_ver_id, active_version->content + " " + content,
            "", active_version);

            active_version->children.push_back(newNode);
            version_map.insert(new_ver_id, newNode);
            active_version = newNode;
        }
        else{
            if(active_version->content.empty()){
                active_version->content += content;
                return;
            }
            active_version->content = active_version->content + " " + content;
        }
        last_modified = time(nullptr);
    }

    void update(string content){
        if(active_version->snapshot_timestamp != 0){
            int new_ver_id = total_versions;
            total_versions++;
            operation_id = count++;
            VersionTreeNode* newNode = 
            new VersionTreeNode(new_ver_id, content, "", active_version);

            active_version->children.push_back(newNode);
            version_map.insert(new_ver_id, newNode);
            active_version = newNode;
        }
        else{
            active_version->content = content;
        }
        last_modified = time(nullptr);
    }

    void snapshot(string message){
        if(active_version->snapshot_timestamp != 0){
            cout << "Error: Active version " << active_version->version_id 
                << " is already a snapshot" << endl;
            return;
        }
        active_version->message = message;
        active_version->snapshot_timestamp = time(nullptr);
        last_modified = time(nullptr);
        cout << "Snapshot taken (version " << active_version->version_id 
        << "): " << message << endl;

    }

    void rollback(int ver_id = -1){
        if(ver_id >= 0){
            VersionTreeNode* temp = version_map.get(ver_id);
            if(temp != nullptr){
                active_version = temp;
                cout << "Active version set to Version_ID: " << ver_id << endl;
            }
            else{
                cout << "Error: Version_ID does not exist" << endl;
            }
        }
        else{
            if(active_version->parent != nullptr){
                active_version = active_version->parent;
                cout << "Active version set to Version_ID: " << active_version->version_id << endl;
            }
        }
    }

    void history(){
        GetSnapshot(root);
    }

};

long long File::count = 0;

#endif