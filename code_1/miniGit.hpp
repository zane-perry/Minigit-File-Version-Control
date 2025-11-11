#pragma once

#include<iostream>
#include<vector>
#include "hash.hpp"

using namespace std;


enum GITOP {init, add, rm, commit, checkout, status};

struct FileNode {
    string name;
    int version;
    FileNode* next;
};

struct BranchNode {
    int commitID;
    string commitMessage;
    BranchNode* next;
    BranchNode* previous;
    FileNode* fileHead;   
};

struct Branch {
    string name; //One word
    int commits;
    BranchNode* branchHead; //Stores the intial commit of the branch
    Branch* next; //Creates a SLL of branches
    HashTable* ht;
};

//*** You can add helper functions if you desire ***//
class MiniGit {
private:    
    BranchNode* commitHead;
    Branch* master; //Points to the master branch
    Branch* currentBranch;
    //int commits;
    //HashTable* ht;
    int hashSize;
    
   

public:
    MiniGit();
    ~MiniGit();

    void init(int hashtablesize);
    bool checkCommit();
    void add(string fileName);
    void rm(string fileName);
    void search(string key);
    string commit(string msg);
    void checkout(string branchName, string commitID);
    void branch(string branchName);
    void printSearchTable();
    void printVersion();
    void printBranches();
    void printFiles();
    void diff(string fileName);
    void status();
    
    
};
//Extra components completed