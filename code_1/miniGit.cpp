#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

#include <filesystem>
namespace fs = std::filesystem;

#include "miniGit.hpp"
#include <vector>


//HELPER FUNCTIONS

//Destructor helper to delete the SLL of a BranchNode
void deleteSLL(FileNode* curr) {
    FileNode* temp;
    
    while(curr != nullptr) {
        temp = curr;
        curr = curr->next;
        delete temp;
    }
}

void deleteDLL(BranchNode* curr) {
    BranchNode* temp;
    
    while(curr != nullptr) {
        temp = curr;
        curr = curr->next;
        deleteSLL(temp->fileHead);
        delete temp;
    }
}
        
        

//Function to recursively make a deep copy of an SLL
//Used every time a new commit is made to copy the list of files to the new commit node
FileNode* deepCopy(FileNode* source) {
    
    if(source == nullptr) {
        return nullptr;
    }
    
    FileNode* copy = new FileNode;
    copy->name = source->name;
    copy->version = source->version;
    copy->next = deepCopy(source->next);
    
    return copy;
}



//Helper to create a new commit node and initialize everything
//Makes a call to the recursive deepCopy function to copy the previous SLL
BranchNode* createNode(int commitID, BranchNode* prev, FileNode* fileHead) {
    BranchNode* nw = new BranchNode;
    nw->commitID = commitID;
    nw->commitMessage = "";
    nw->previous = prev;
    nw->next = nullptr;
    nw->fileHead = deepCopy(fileHead);
    return nw;
}

//Helper to create a new branch
//Initializes a new Node with a BranchNode head that contains a (deep) copy of the previous File SLL
//Also creates a new hash search table
Branch* createBranch(string branchName, BranchNode* current, int hashSize) {
    Branch* nw = new Branch;
    nw->name = branchName;
    nw->commits = 0;
    nw->branchHead = createNode(0, nullptr, current->fileHead);
    nw->next = nullptr;
    nw->ht = new HashTable(hashSize);
    return nw;
}



//Helper function to create a filename given the name and version of a file
string makeFileName(FileNode* file) {
    return file->name + "__" + to_string(file->version);
}


//Helper function to create a new file or overwrite an old one (can be used in either direction)
void copyFile(string oldFile, string newFile) {
    
    ofstream toCreate;
    toCreate.open(newFile); //Creates a new file if it doesn't exist, opens an old one if it does
            
    ifstream toRead;
    toRead.open(oldFile); //Locates the file to be read from to copy into the other file
    string line;
    
    while(getline(toRead, line)) {
        toCreate << line + "\n"; //Copies the file line by line into the new file
    }
    
    
    toCreate.close();
    toRead.close();
    
}


//Helper function to compare if two files are identical (both files should exist already)
bool compareFiles(string newFile, string existingFile) {
    ifstream current;
    current.open(newFile);
    
    string currentFile;
    string str1;
    while(getline(current, str1)) {
        currentFile += str1; //Adds every line of a file to a single string
    }
    
    ifstream old;
    old.open(existingFile);
    string oldFile;
    string str2;
    
    while(getline(old, str2)) {
        oldFile += str2; //Adds every line of a file to a single string
    }
    
    current.close();
    old.close();
    
    return currentFile == oldFile; //Compares both file strings. If they are the same, the files are identical
}

//Helper to find a Branch with a given name
Branch* findBranch(string branchName, Branch* current) {
    while(current != nullptr) {
        if(current->name == branchName) {
            return current;
        }
        current =  current->next;
    }
    return nullptr;
}




//MAIN FUNCTIONS


//Constructor for the MiniGit class
//Initializes the commitHead and currentBranch to null
MiniGit::MiniGit() {
    commitHead = nullptr;
    currentBranch = nullptr;
}


MiniGit::~MiniGit() {   
    // Any postprocessing that may be required
    fs::remove_all(".minigit");
    
    if(commitHead != nullptr || currentBranch != nullptr) {
        Branch* curr = master;
        Branch* temp;

        while(curr != nullptr) {
            temp = curr;
            curr = curr->next;

            deleteDLL(temp->branchHead);
            delete temp->ht;
            delete temp;
        }
    }

}


//Initializer function for Minigit (not the constructor)
//When prompted by user, deletes any leftover minigit folders,
//creates a new minigit directory
//and initializes the first (master) branch and commit node
void MiniGit::init(int hashtablesize) {
    fs::remove_all(".minigit");
    fs::create_directory(".minigit");
    hashSize = hashtablesize;
    
    
    Branch* masterBranch = new Branch;
    masterBranch->name = "master";
    masterBranch->next = nullptr;
    master = masterBranch;
    currentBranch = masterBranch;
    
    commitHead = createNode(0, nullptr, nullptr);
    currentBranch->branchHead = commitHead;
    currentBranch->commits = 0;
    currentBranch->ht = new HashTable(5);
    
    
    cout << "Minigit repository initialized" << endl;
}

//Helper function to check whether the current commit is the most recent in the current branch
bool MiniGit::checkCommit() {
    return currentBranch->commits == commitHead->commitID;
}


//Function to add a file to the SLL in the current commit node
void MiniGit::add(string fileName) {
 
    //Checks the entire SLL in the current commit for a fileName that matches what is being added
    FileNode* temp = commitHead->fileHead;
    while(temp != nullptr) {
        if(temp->name == fileName) {
            cout << fileName << " has already been added to the directory" << endl;
            return;
        }
        temp = temp->next;
    }
    
    
    
    //Initializes a new FileNode if duplicate isn't found
    FileNode* toAdd = new FileNode;
    toAdd->name = fileName;
    toAdd->version = 0;
    toAdd->next = nullptr;
    
    //Border case for when the SLL is empty to begin with
    FileNode* curr = commitHead->fileHead;
    if(curr == nullptr) {
        commitHead->fileHead = toAdd;
    }
    else { //Adds new FileNode to the end of the current SLL
        while(curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = toAdd;
    }
    
    cout << fileName << " added successfully" << endl;
   
}

//Function to remove a file from the SLL in the current commit
void MiniGit::rm(string fileName) {
    
    //Border case for when the current SLL is empty
    FileNode* curr = commitHead->fileHead;
    if(curr == nullptr) {
        cout << "No files exist in the current version" << endl;
        return;
    }
    //Border case for when the target file is the head of the SLL
    if(curr->name == fileName) {
        commitHead->fileHead = curr->next;
        delete curr;
        cout << fileName << " deleted successfully" << endl;
        return;
    }
        
    //Searches the SLL to find the target node and remove it from the SLL
    while(curr->next != nullptr) {
        if(curr->next->name == fileName) {
            FileNode* temp = curr->next;
            curr->next = temp->next;
            delete temp;
            cout << fileName << " deleted successfully" << endl;
            return;
        }
        curr = curr->next;
    }
    
    //If function reaches this point, the file was not present in the SLL
    cout << fileName << " is not in the current version" << endl;
}


//Function to print the current hash table. Utilizes print function from hash.cpp
void MiniGit::printSearchTable()
{
     currentBranch->ht->printTable();
}


//Function to search the hash table if a given key had been added (implemented in hash.cpp)
void MiniGit::search(string key)
{
    currentBranch->ht->searchItem(key);
    
}

//Function to commit the changes made in a current file setup
string MiniGit::commit(string msg) {
    
    
    
    //Traverses the entire DLL to make sure the given key is unique
    //Assumes the current commit is the most recent due to previous test, so
    //DLL only needs to be traversed in one direction
    BranchNode* curr = commitHead;
    while(curr != nullptr) {
        if(curr->commitMessage == msg) {
            cout << "A commit already has this key" << endl;
            return "";
        }
        curr = curr->previous;
    }
    
    
    
    //Splits the given key into separate words using a space as a delimiter
    stringstream s(msg);
    string str;
    vector<string> keys;
    
    while(getline(s, str, ' ')) {
        keys.push_back(str);
    }
    
    //Checks that no more than 3 words were used in the current key
    if(keys.size() > 3) {
        cout << "No more than 3 words allowed for a commit key" << endl;
        return "";
    }
    
    
    
    
    
    FileNode* file = commitHead->fileHead;
    
    //Checks that there are any files in the SLL to be checked or committed
    if(file == nullptr) {
        cout << "No files in directory to commit" << endl;
        return "";
    }
    
    bool changed = false;
    
    
    while(file != nullptr) {
        string fileName = makeFileName(file);
        if(!std::filesystem::exists(".minigit/" + fileName)) { //Checks if the current file has an existing copy already
            copyFile(file->name, ".minigit/" + fileName);
            changed = true;
        }
        else if (!compareFiles(file->name, ".minigit/" + fileName)) { //Checks if an existing file is different from the one being committed
            file->version++;
            fileName = makeFileName(file);
            copyFile(file->name, ".minigit/" + fileName);
            changed = true;
        }
        
        
        file = file->next;
    }
    
    if(!changed) { //Checks if all of the current files were unchanged
        cout << "No changes were made to existing files in commit" << endl;
        return "";
    }
    
    //After all checks have been made, the commit changes can be made
    
    //Inserts each word of the key into the search hash table
    for(unsigned int i = 0; i < keys.size(); i++) {
        currentBranch->ht->insertItem(keys.at(i), commitHead->commitID);
    }
    
    //Sets the current commit to the given key
    commitHead->commitMessage = msg;
    
    //Initializes a new DLL Node and moves to the next commit node
    BranchNode* next = createNode(commitHead->commitID + 1, commitHead, commitHead->fileHead);
    commitHead->next = next;
    commitHead = next;
    
    //Increments the count of commits to check the most recent version
    currentBranch->commits++;
    
    
    return to_string(commitHead->previous->commitID); //should return the commitID of the commited DLL node
}




//Function to view a past commit or a different branch
void MiniGit::checkout(string branchName, string commitID) {
    
    //Pointer to the branch with the given name
    Branch* currBranch = findBranch(branchName, master);

    //Checks to see if the given branchName exists
    if(currBranch == nullptr) {
        cout << branchName << " branch does not exist" << endl;
        return;
    }

    //Integer to keep track of the destined commit Node
    int dest;
    
    //Case for when user enters HEAD, sets dest to the most recent commitID
    if(commitID == "HEAD") {
        dest = currBranch->commits;
    }
    else {
        //Converts the given ID into an integer to be searched for
        dest = stoi(commitID);
    }

    //Checks that the given ID is within the bounds of the current DLL
    if(dest < 0 || dest > currBranch->commits) {
        cout << "Invalid commit ID" << endl;
        return;
    }

    //Sets the currentBranch to the branch with the given name
    //Sets the commitHead to the head of the current branch
    currentBranch = currBranch;
    commitHead = currentBranch->branchHead;
    BranchNode* curr = commitHead;
    
    //Traverses the current DLL to find the given commit number, depending on if the given key
    //is less than or greater than the current commit number
    //Should not go out of bounds because of previous checks
    while(curr->commitID != dest) {     
        if(dest < curr->commitID) {
            curr = curr->previous;
        }
        else {
            curr = curr->next;
        }
    }

    //Sets the current commit to the found commit node
    commitHead = curr;
    

    //Copies the files from the old commit into the current versions (reverse of the commit function)
    FileNode* file = commitHead->fileHead;
    while(file != nullptr) {
        string fileName = makeFileName(file);
        copyFile(".minigit/" + fileName, file->name);
        file = file->next;
    }
    
    cout << "Reverted to commit " << dest << " in " << branchName << " branch" << endl;

}

//Function to create a new branch
void MiniGit::branch(string branchName) {
    
    //Check to see if a branch already ecxists with the given name
    Branch* duplicate = findBranch(branchName, master);
    
    if(duplicate != nullptr) {
        cout << branchName << " branch already exists" << endl;
        return;
    }
    
    //Creates a new branch with the given name (initializes a new DLL)
    //The new commitHead contains a deep copy of the current SLL
    Branch* toAdd = createBranch(branchName, commitHead, hashSize);
    
    Branch* temp = currentBranch;
    
    //Traverses to find the end of the branch SLL
    while(temp->next != nullptr) {
        temp = temp->next;
    }
    
    temp->next = toAdd;
    
    currentBranch = toAdd;
    commitHead = toAdd->branchHead;
    
    cout << branchName << " branch created" << endl;
    
}

//Function that prints the current branch and commit the user is in
void MiniGit::printVersion() {
    cout << "Currently in " << currentBranch->name << " branch, commit " << commitHead->commitID << " out of " << currentBranch->commits << endl;
}

//Function to print all of the created branches and the number of commits they have
void MiniGit::printBranches() {
    
    cout << "Branches:" << endl;
    Branch* curr = master;
    while(curr != nullptr) {
        cout << curr->name << ", " << curr->commits << " commits" << endl;
        curr = curr->next;
    }
}

//Function to print all of the files in the current commit
void MiniGit::printFiles() {
    
    cout << "Files in current commit:" << endl;
    FileNode* curr = commitHead->fileHead;
    while(curr != nullptr) {
        cout << curr->name << "(version " << curr->version << ") ";
        curr = curr->next;
    }
    cout << endl;
    
    
}


//Function to print the first difference between a given file and the version stored in the most recent commit
void MiniGit::diff(string fileName) {
    
    //Traverses the current File SLL to find the file with the given name
    FileNode* found = commitHead->fileHead;
    while(found != nullptr && found->name != fileName) {
        found = found->next;
    }
    
    //Check to see whether that file exists in the most recent commit
    if(found == nullptr) {
        cout << fileName << " is not in the most recent commit" << endl;
        return;
    }
    
    
    //Stream to store the current file
    ifstream current;
    current.open(fileName);
    string str1;
    
    //Stream to hold the stored file
    string existingFile = ".minigit/" + makeFileName(found);
    ifstream old;
    old.open(existingFile);
    string str2;
    
    //Integer to store the current line being checked
    int line = 0;
    
    while(getline(old, str2)) {
        if(!getline(current, str1)) { //Checks if the existing file ends before the stored one
            cout << "First difference at line " << line << endl;
            cout << "With difference:" << endl;
            cout << "+" << line << ": " << str2 << endl;
            cout << "-" << line << ":" << endl;
            return;
        }
        if(str1 != str2) { //Checks if the current line is different between files
            cout << "First difference at line " << line << endl;
            cout << "With difference:" << endl;
            cout << "+" << line << ": " << str2 << endl;
            cout << "-" << line << ":" << str1 << endl;
            return;
        }
        line++;
    }
    
    if(getline(current, str1)) { //Checks if the stored file ends before the existing one
        cout << "First difference at line " << line << endl;
        cout << "With difference:" << endl;
        cout << "+" << line << ": " << endl;
        cout << "-" << line << ":" << str1 << endl;
        return;
    }
    
    //If this code is reached, the files are identical
    cout << "No changes made to file" << endl;
    
    current.close();
    old.close();
    
}

//Function to print all of the files that have been changed from the most recent commit
void MiniGit::status() {
    
    cout << "Files that have been changed:" << endl;
    bool changes = false;
    FileNode* curr = commitHead->fileHead;
    
    //Traverses the file SLL and checks each file with the version stored in the minigit repository
    while(curr != nullptr) {
        string currFileName = makeFileName(curr);
        if(!compareFiles(curr->name, ".minigit/" + currFileName)) {
            cout << curr->name << " ";
            changes = true;
        }
        curr = curr->next;
        
    }
        
    //Checks if any files have changed
    if(!changes) {
        cout << "Files are up to date with " << currentBranch->name;
    }
    
    cout << endl;
        
    
}

//Extra components completed