#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <iostream>
#include <sstream>
#include "stringhashing.hpp"
#include "File.hpp"
#include "Heap.hpp"

using namespace std; 

class FileSystem{
private:
    static long long count; 
    hashMapString files;

public:
    void run(string input_command) {
        stringstream ss(input_command);
        string command, FileName;
        ss >> command;

        if(command == "CREATE"){
            if(!(ss >> FileName)){
                cout << "Error: No Filename mentioned" << endl;
            } 
            else{
                if(files.get(FileName)){
                    cout << "This file already exists" << endl;
                } 
                else{
                    File *f = new File(FileName);
                    files.insert(FileName, f);
                    cout << FileName << " created" << endl;
                }
            }
        }

        else if(command == "READ") {
            if(!(ss >> FileName)){
                cout << "Error: No Filename mentioned" << endl;
            } 
            else{
                File* f = files.get(FileName);
                if(f){
                    cout << f->read() << endl;
                } 
                else{
                    cout << "Error: File not found" << endl;
                }
            }
        }

        else if(command == "INSERT"){
            if(!(ss >> FileName)){
                cout << "Error: No Filename mentioned" << endl;
            } 
            else{
                string content;
                getline(ss, content);
                File* f = files.get(FileName);
                if(content.empty()){
                    cout << "Error: No content provided to insert" << endl;
                    return;
                }
                if(f){
                    f->insert(content.substr(1));
                } 
                else{
                    cout << "Error: File not found" << endl;
                }
            }
        }

        else if(command == "UPDATE"){
            if(!(ss >> FileName)){
                cout << "Error: No Filename mentioned" << endl;
            } 
            else{
                string content;
                getline(ss, content);
                File* f = files.get(FileName);
                if(f){
                    f->update(content.substr(1));
                    cout << FileName << " updated" << endl;
                }
                else{
                    cout << "Error: File not found" << endl;
                }
            }
        }

        else if(command == "SNAPSHOT"){
            if(!(ss >> FileName)){
                cout << "Error: No Filename mentioned" << endl;
            } 
            else{
                string msg;
                getline(ss, msg);

                if(msg.empty()){
                    cout << "Error: No snapshot message provided" << endl;
                    return;
                }
                File* f = files.get(FileName);
                if(f){
                    f->snapshot(msg.substr(1));
                } 
                else{
                    cout << "Error: File not found" << endl;
                }
            }
        }

        else if(command == "ROLLBACK"){
            if(!(ss >> FileName)){
                cout << "Error: No Filename mentioned" << endl;
            } 
            else{
                File* f = files.get(FileName);
                if(f){
                    int ver_id;
                    if(ss >> ver_id){
                        f->rollback(ver_id);
                    } 
                    else{
                        f->rollback();
                    }
                } 
                else{
                    cout << "Error: File not found" << endl;
                }
            }
        }

        else if(command == "HISTORY"){
            if(!(ss >> FileName)){
                cout << "Error: No Filename mentioned" << endl;
            } 
            else{
                File* f = files.get(FileName);
                if (f) {
                    f->history();
                } else {
                    cout << "Error: File not found" << endl;
                }
            }
        }

        else if(command == "RECENT_FILES"){
            int num;
            if(!(ss >> num)){
                cout << "Error: Please specify a number" << endl;
            } 
            else if(num <= 0){
                cout << "Error: Please enter a positive number" << endl;
            }
            else{
                Heap h("RECENT_FILES");
                vector<File*> all_files = files.collectFiles();
                for (File* f:all_files) {
                    h.insert(f);
                }

                cout << "RECENT FILES:" << endl;
                if(num>(int)all_files.size()){
                    cout << "Only " << all_files.size() << " files present" << endl;
                    cout << "Displaying available files" << endl;
                    num = all_files.size();
                }
                for(int i = 0; i<num; i++){
                    File* f = h.get();
                    cout << f->FileName << endl;
                    cout << "last modified: " << ctime(&(f->last_modified)) << endl;
                }
            }
        }

        else if(command == "BIGGEST_TREES"){
            int num;
            if(!(ss >> num)){
                cout << "Error: Please specify a number" << endl;
            } 
            else if(num <= 0){
                cout << "Error: Please enter a positive number" << endl;
            }
            else{
                Heap h("BIGGEST_TREES");
                vector<File*> all_files = files.collectFiles();
                for(File* f:all_files){
                    h.insert(f);
                }

                cout << "BIGGEST_TREES:" << endl;
                if(num>(int)all_files.size()){
                    cout << "Only " << all_files.size() << " files present" << endl;
                    cout << "Displaying available files" << endl;
                    num = all_files.size();
                }
                for(int i = 0; i<num; i++){
                    File* f = h.get();
                    cout << f->FileName << ": " << f->total_versions << endl;
                }
            }
        }

        else{
            cout << "Error: Enter a valid command" << endl;
        }
    }
};

#endif