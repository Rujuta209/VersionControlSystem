#ifndef VERSIONTREENODE_H
#define VERSIONTREENODE_H

#include<iostream>
#include<string>
#include<vector>
#include<ctime>

using namespace std;

class VersionTreeNode{
public:
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;
    VersionTreeNode* parent;
    vector<VersionTreeNode*> children;

    VersionTreeNode(int id, string content="", 
        string msg ="", VersionTreeNode* par=nullptr){

            this->version_id = id;
            this->content = content;
            this->message = msg;
            this->created_timestamp = time(nullptr);
            this->snapshot_timestamp = 0;
            this->parent = par;
    }

};

#endif