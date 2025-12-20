#include<iostream>
#include<string>
#include<sstream>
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

long long FileSystem::count = 0;


int main(){
    FileSystem MyFiles;
    string commandlist;

    cout << "Enter commands: (Type QUIT to exit)" << endl;
    while(true){
        getline(cin, commandlist);
        if(commandlist == "QUIT"){
            break;
        }
        MyFiles.run(commandlist);
    }
    
}