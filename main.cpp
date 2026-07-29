#include<iostream>
#include<string>
#include<ctime>
#include<vector>
#include<sstream>
using namespace std;

struct TreeNode{
    int version_id;
    string content;
    string message; // Empty if not a snapshot
    time_t created_timestamp;
    time_t snapshot_timestamp; // Null if not a snapshot
    TreeNode* parent;
    vector<TreeNode*> children;

    //Destructor
    ~TreeNode(){
        for(TreeNode* child : children){
            delete child;
        }
    }
};


class version_hash_map{
    vector <TreeNode*> v;
public:
    TreeNode* get(int x){
        return v[x];
    }
    void add(TreeNode* node){
        v.push_back(node);
    }
};


struct File{

    TreeNode* root; // Your implementation of the tree
    TreeNode* active_version;
    version_hash_map version_map; // Your implementation of the HashMap
    int total_versions;

    //Additional data members that I have added for System Wide-Analytics
    time_t last_modified;
    long long index_recent_files;
    long long index_biggest_trees;
    string name;

public:

    File(string filename){
        name=filename;
        root = new TreeNode;
        root->message="Initial Snapshot";
        active_version=root;

        total_versions=0;
        time(&active_version->created_timestamp);
        time(&active_version->snapshot_timestamp);
        active_version->parent=nullptr;
        active_version->content="";
        active_version->version_id=total_versions;
        total_versions++;

        version_map.add(active_version);

        time(&last_modified);
    }
    ~File() {
        // cout<<"Destroying all versions of the file\n";
        delete root;
    }
    string read(){
        return active_version->content;
    }

    void insert(string to_insert_content){
        if (active_version->message!=""){
            TreeNode* child=new TreeNode;

            active_version->children.push_back(child);
            child->parent=active_version;
            active_version=child;

            time(&active_version->created_timestamp);
            active_version->content=to_insert_content;
            active_version->version_id=total_versions;
            active_version->message="";
            version_map.add(active_version);
            total_versions++;

        }
        else{
            active_version->content=active_version->content+to_insert_content;
        }
        time(&last_modified);
    }

    void update(string to_insert_content){
        if (active_version->message!="")
        {
            insert(to_insert_content);
        }
        else{
            active_version->content=to_insert_content;
            time(&last_modified);
        }
    }

    void snapshot(string message){
        if (active_version->message!=""){
            cout<<"Already snapshotted\n";
        }
        else{
            active_version->message=message;
            time(&active_version->snapshot_timestamp);
        }
    }

    void rollback(int versionID=-1){
        if (versionID==-1){
            if (!active_version->parent){
                cout<<"Invalid command! The parent of the active version does not exist\n";
            }
            else active_version=active_version->parent;
        }
        else if (versionID>=total_versions){
            // cout<<total_versions<<"\n";
            // cout<<versionID<<"\n";
            cout<<"Invalid versionID! No such version exits\n";
        }
        else{
            active_version=version_map.get(versionID);
        }
    }

    void history(){
        TreeNode* current_node=active_version;
        if (current_node->message!=""){
            tm* local_tm_created=localtime(&current_node->created_timestamp);
            char created_buffer[80];
            strftime(created_buffer, sizeof(created_buffer), "%Y-%m-%d %H:%M:%S", local_tm_created);
            tm* local_tm_snapshot=localtime(&current_node->snapshot_timestamp);
            char snapshot_buffer[80];
            strftime(snapshot_buffer, sizeof(snapshot_buffer), "%Y-%m-%d %H:%M:%S", local_tm_snapshot);
            cout<<"Version ID: "<<current_node->version_id
            <<" Time Created: "<<created_buffer
            <<" Time Snapshotted: "<<snapshot_buffer
            <<" Snapshot Message: "<<current_node->message<<endl;
            current_node=current_node->parent;
        }
        else current_node=current_node->parent;
        while (current_node!=nullptr)
        {
            tm* local_tm_created=localtime(&current_node->created_timestamp);
            char created_buffer[80];
            strftime(created_buffer, sizeof(created_buffer), "%Y-%m-%d %H:%M:%S", local_tm_created);
            tm* local_tm_snapshot=localtime(&current_node->snapshot_timestamp);
            char snapshot_buffer[80];
            strftime(snapshot_buffer, sizeof(snapshot_buffer), "%Y-%m-%d %H:%M:%S", local_tm_snapshot);
            cout<<"Version ID: "<<current_node->version_id
                <<" Time Created: "<<created_buffer
                <<" Time Snapshotted: "<<snapshot_buffer
                <<" Snapshot Message: "<<current_node->message<<endl;
            current_node=current_node->parent;
        }
    }
};

long long hash_function(string& s){
    int MOD = 100003;
    int power=79; //prime numebr near 79, ASCII value from ,(44) to z(122)
    int current_power=1;
    int hash_value=0;
    for (int i = 0; i < s.length(); i++)
    {
        hash_value+=((s[i]-','+1)*current_power)%MOD;
        current_power=(current_power*power)%MOD;
    }
    return (hash_value)%MOD;
}

class file_hash_map{
int MOD= 100003; //A prime number near 100,000
vector <vector<pair<File*,string>>> v;
public:
    file_hash_map(){
        v.resize(MOD);
    }

    ~file_hash_map() {
        for (auto& bucket : v) {
            for (auto& p : bucket) {
                delete p.first; // p.first is the File*
            }
        }
    }

    void insert(string filename,File* node){
        long long ind=hash_function(filename);
        for (int i=0; i< v[ind].size(); i++){
            if (v[ind][i].second==filename){
                cout<<"A file with this name already exists\n";
                return;
            }  
        }
        v[ind].push_back({node,filename});
    }

    File* get(string filename){
        long long ind = hash_function(filename);
        for (int i = 0; i < v[ind].size(); i++)
        {
            if (v[ind][i].second==filename) return v[ind][i].first;
        }
        return nullptr;
    }
};

class biggest_trees_heap{
vector <File*> v;
public:
    void insert(File* node){
        v.push_back(node);
        int i=v.size()-1;
        v[i]->index_biggest_trees=i;
        while ((i-1)/2>=0 && v[(i-1)/2]->total_versions<v[i]->total_versions)
        {
            v[i]->index_biggest_trees=(i-1)/2;
            v[(i-1)/2]->index_biggest_trees=i; 
            swap(v[(i-1)/2],v[i]);
            i=(i-1)/2;           
        }
    }
    
    void update_position(File* node){
        int i=node->index_biggest_trees;
        while ((i-1)/2>=0 && v[(i-1)/2]->total_versions<v[i]->total_versions)
        {
            v[i]->index_biggest_trees=(i-1)/2;
            v[(i-1)/2]->index_biggest_trees=i; 
            swap(v[(i-1)/2],v[i]);           
        }
        node->index_biggest_trees=i;
    }

    void biggest_trees(int num){
        vector <File*> display;
        if (num<=0){
            cout<<"Invalid Numerical Argument ! \n";
            cout<<"BIGGEST_TREES [num] here num must be positive\n";
            return;
        }
        if (num>v.size()){
            cout<<"There are just "<<v.size()<<" files in the file system. Displaying them....\n";
        }
        int n=v.size();
        for (int i = 0; i < min(num,n); i++)
        {
            display.push_back(v[0]);
            File* current = v[v.size()-1];
            v.pop_back();
            int index=0;
            v[0]=current;
            while (2*index+2<v.size() && v[index]->total_versions<max(v[2*index+1]->total_versions,v[2*index+2]->total_versions))
            {
                int ind; //ind is the index storing the larger total_versions value among the children of index
                if (v[2*index+1]->total_versions>v[2*index+2]->total_versions){
                    ind = 2*index+1;
                }
                else ind=2*index+2;
                v[ind]->index_biggest_trees=index;
                v[index]->index_biggest_trees=ind;
                swap(v[ind],v[index]);
                index=ind;
            }
            if (2*index+1<v.size() && v[index]->total_versions<v[2*index+1]->total_versions){
                int ind=2*index+1;
                v[ind]->index_biggest_trees=index;
                v[index]->index_biggest_trees=ind;
                swap(v[ind],v[index]);
                index=ind;
            }
        }
        for (int i = 0; i < display.size(); i++)
        {
            cout<<"File Name:"<<display[i]->name<<" "<<" Version Count: "<<display[i]->total_versions<<"\n";
        }
        for (int i = 0; i < display.size(); i++)
        {
            insert(display[i]);
        }
    }
};

class recent_files_heap{
vector <File*> v;
public:
    void insert(File* node){
        v.push_back(node);
        int i=v.size()-1;
        v[i]->index_recent_files=i;
        while ((i-1)/2>=0 && v[(i-1)/2]->last_modified<v[i]->last_modified)
        {
            v[i]->index_recent_files=(i-1)/2;
            v[(i-1)/2]->index_recent_files=i; 
            swap(v[(i-1)/2],v[i]);
            i=(i-1)/2;           
        }
    }

    void update_position(File* node){
        int i=node->index_recent_files;
        while ((i-1)/2>=0 && v[(i-1)/2]->total_versions<v[i]->total_versions)
        {
            v[i]->index_recent_files=(i-1)/2;
            v[(i-1)/2]->index_recent_files=i; 
            swap(v[(i-1)/2],v[i]);           
        }
    }

    void recent_files(int num){
        if (num<=0){
            cout<<"Invalid Numerical Argument ! \n";
            cout<<"RECENT_FILES [num] here num must be positive\n";
            return;
        }
        vector <File*> display;
        if (num>v.size()){
            cout<<"There are just "<<v.size()<<" files in the file system. Displaying them....\n";
        }
        int n=v.size();
        for (int i = 0; i < min(num,n); i++)
        {
            display.push_back(v[0]);
            File* current = v[v.size()-1];
            v.pop_back();
            int index=0;
            v[0]=current;
            while (2*index+2<v.size() && v[index]->last_modified<max(v[2*index+1]->last_modified,v[2*index+2]->last_modified))
            {
                int ind; //ind is the index storing the larger last_modified value among the children of index
                if (v[2*index+1]->last_modified>v[2*index+2]->last_modified){
                    ind = 2*index+1;
                }
                else ind=2*index+2;
                v[ind]->index_recent_files=index;
                v[index]->index_recent_files=ind;
                swap(v[ind],v[index]);
                index=ind;
            }
            if (2*index+1<v.size() && v[index]->last_modified<v[2*index+1]->last_modified){
                int ind=2*index+1;
                v[ind]->index_recent_files=index;
                v[index]->index_recent_files=ind;
                swap(v[ind],v[index]);
                index=ind;
            }
        }
        for (int i = 0; i < display.size(); i++)
        {
            // time_t x=time(NULL);
            tm* local_tm=localtime(&display[i]->last_modified);
            char buffer[80];
            strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_tm);
            cout<<"File Name:"<<display[i]->name<<" "<<" Last Modified: "<<buffer<<"\n";
        }
        for (int i = 0; i < display.size(); i++)
        {
            insert(display[i]);
        }
    }
};


class File_System{
    file_hash_map filemap;
    int total_files;
    biggest_trees_heap BIGGEST_TREES_HEAP;
    recent_files_heap RECENT_FILES_HEAP;
public:
    void file_create(string filename){
        if (filename==""){
            cout<<"Filename should be a non empty string\n";
            return;
        }
        File* node = new File(filename);
        time(&node->last_modified);
        filemap.insert(filename,node);
        total_files++;
        //Insert the to the file both the heaps
        BIGGEST_TREES_HEAP.insert(node);
        RECENT_FILES_HEAP.insert(node);
    }

    void file_read(string filename){
        if (filename==""){
            cout<<"Filename should be a non empty string\n";
            return;
        }
        File* node = filemap.get(filename);
        if (node==nullptr){
            cout<<"File not found\n";
            return;
        }
        cout<<node->read()<<"\n";
    }

    void file_insert(string filename,string content){
        if (filename==""){
            cout<<"Filename should be a non empty string\n";
            return;
        }
        File* node = filemap.get(filename);
        if (node==nullptr){
            cout<<"File not found\n";
            return;
        }
        node->insert(content);
        //Update the position of the file in both the heaps
        RECENT_FILES_HEAP.update_position(node);
        BIGGEST_TREES_HEAP.update_position(node);
    }

    void file_update(string filename, string content){
        if (filename==""){
            cout<<"Filename should be a non empty string\n";
            return;
        }
        File* node = filemap.get(filename);
        if (node==nullptr){
            cout<<"File not found\n";
            return;
        }
        node->update(content);
        //Update the position of the file in both the heaps
        RECENT_FILES_HEAP.update_position(node);
        BIGGEST_TREES_HEAP.update_position(node);
    }

    void file_snapshot(string filename="", string message=""){
        if (message==""){
            cout<<"Snapshot message must be a non empty string\n";
            return;
        }
        if (filename==""){
            cout<<"Filename should be a non empty string\n";
            return;
        }
        File* node = filemap.get(filename);
        if (node==nullptr){
            cout<<"File not found\n";
            return;
        }
        time(&node->last_modified);
        node->snapshot(message);
        //Update the position in the BIGGEST_TRESS_HEAP
        BIGGEST_TREES_HEAP.update_position(node);
    }

    void file_rollback(string filename,int versionID=-1){
        if (filename==""){
            cout<<"Filename should be a non empty string\n";
            return;
        }
        File* node = filemap.get(filename);
        if (node==nullptr){
            cout<<"File not found\n";
            return;
        }
        node->rollback(versionID);
    }

    void file_history(string filename){
        if (filename==""){
            cout<<"Filename should be a non empty string\n";
            return;
        }
        File* node = filemap.get(filename);
        if (node==nullptr){
            cout<<"File not found\n";
            return;
        }
        node->history();
    }

    void recent_files(int num){
        RECENT_FILES_HEAP.recent_files(num);
    }

    void biggest_trees(int num){
        BIGGEST_TREES_HEAP.biggest_trees(num);
    } 
};

int main(){
    File_System MyGit;

    string command, filename, message;
    
    string input_line; // A string for storing the complete input line
    cout<<"Welcome to MyGit\n";
    cout<<"Type EXIT to quit the program\n";
    while (true) {
        cout << ">> ";
        getline(cin, input_line);
        stringstream ss(input_line);
        command = "";   // Reset variables for each loop iteration
        filename = "";
        message = "";

        ss >> command;  // Extract the first word as the command
        ss >> filename; // Extract the second word as the filename

        // I have assumed the rest of the input as message (which can contain spaces),
        // use getline again on the stringstream. std::ws skips any leading whitespace.
        getline(ss >> ws, message);

        // Processing the commands
        if (command=="CREATE"){
            MyGit.file_create(filename);
        }
        else if (command=="READ"){
            MyGit.file_read(filename);
        }
        else if (command=="SNAPSHOT") {
            MyGit.file_snapshot(filename, message);
        }
        else if (command=="INSERT") {
            MyGit.file_insert(filename, message);
        }
        else if (command=="UPDATE"){
            MyGit.file_update(filename,message);
        }
        else if (command == "HISTORY") {
            MyGit.file_history(filename);
        }
        else if (command == "ROLLBACK") {
            int num=0;
            bool possible=true;
            for (int i = 0; i < message.length(); i++)
            {
                if (message[i]-'0'<0 || message[i]-'0'>9){
                    cout<<"INVALID COMMAND: ROLLBACK <filename> [versionID] here [versionID] must be a non-negative integer\n";
                    possible=false;
                    break;
                }
                else num=10*num+(message[i]-'0');
            }
            if (message=="") MyGit.file_rollback(filename);
            else if (possible) MyGit.file_rollback(filename,num);
        }
        else if (command=="RECENT_FILES"){
            int num=0;
            bool possible=true;
            for (int i = 0; i < filename.length(); i++)
            {
                if (filename[i]-'0'<0 || filename[i]-'0'>9){
                    cout<<"INVALID COMMAND: RECENT_FILES [num] here [num] must be a positive integer\n";
                    possible=false;
                    break;
                }
                else num=10*num+(filename[i]-'0');
            }
            if (possible) MyGit.recent_files(num);
        }
        else if (command=="BIGGEST_TREES"){
            int num=0;
            bool possible=true;
            for (int i = 0; i < filename.length(); i++)
            {
                if (filename[i]-'0'<0 || filename[i]-'0'>9){
                    cout<<"INVALID COMMAND: BIGGEST_TREES [num] here [num] must be a positive integer\n";
                    possible=false;
                    break;
                }
                else num=10*num+(filename[i]-'0');
            }
            if (possible){
                MyGit.biggest_trees(num);
            }
        }
        else if (command=="EXIT"){
            break;
        }
        else if (!command.empty()) {
            std::cout << "Unknown command: " << command << std::endl;
        }
    }

}