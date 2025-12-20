#include "FileSystem.hpp"
#include<iostream>
#include<string>

using namespace std;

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





