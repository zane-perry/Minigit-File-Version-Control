// CPP program to implement hashing with chaining
#include<iostream>
#include "hash.hpp"


using namespace std;

//HELPER FUNCTIONS

//Destructor helper to delete the SLL of a hash table index
void deleteHash(HashNode* curr) {
    HashNode* temp;
    while(curr != nullptr) {
        temp = curr;
        curr = curr->next;
        delete temp;
    }
}

//Helper to check for an existing key in a hash table
HashNode* searchList(string key, HashNode* curr) {
    while(curr != nullptr) {
        if(key == curr->key) {
            return curr;
        }
    }
    
    
    return nullptr;
}



//MAIN FUNCTIONS



//creates a new LL node for the hashtable with the given key and next value
HashNode* HashTable::createNode(string key, HashNode* next)
{
    HashNode* nw = new HashNode;
    nw->key = key;
    nw->next = next;
    return nw;
}

//Initializes a new hashtable with the given table size
HashTable::HashTable(int bsize)
{
   tableSize = bsize;
    table = new HashNode*[tableSize];
    for(int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
}


//Destructor
HashTable::~HashTable() {
    for(int i = 0; i < tableSize; i++) {
        deleteHash(table[i]);
    }
}


//function to calculate hash function
unsigned int HashTable::hashFunction(string s)
{
    int total = 0;
    for(unsigned int i = 0; i < s.length(); i++) {
        total += s.at(i);
    }
    
    return total % tableSize;
}


//function to search
//returns the node with the given key or nullptr if not found
HashNode* HashTable::searchItem(string key)
{
    unsigned int index = hashFunction(key);
    
    HashNode* curr = table[index];
    while(curr != nullptr) {
        if(curr->key == key) {
            
            cout << "Commits with key " << key << ": ";
            
            for(unsigned int i = 0; i < curr->commitNums.size(); i++) {
                cout << curr->commitNums.at(i) << ",";
            }
            
            cout << endl;
            return curr;
        }
        curr = curr->next;
    }

    //TODO
    
    cout << "Search key not found" << endl;
    
    return NULL;
    
}


//function to insert
bool HashTable::insertItem(string key, int cNum)
{
    unsigned int index = hashFunction(key);
    
    HashNode* curr = table[index];
    while(curr != nullptr) {
        if(curr->key == key) {
            curr->commitNums.push_back(cNum);
            return true;
        }
        curr = curr->next;
    }
    
    
    HashNode* toAdd;
    if(table[index] == nullptr) {
        toAdd = createNode(key, nullptr); 
    }
    else {
        toAdd = createNode(key, table[index]);
    }
   
    toAdd->commitNums.push_back(cNum);
    table[index] = toAdd;
    
    
    //TODO
    return false;
}


// function to display hash table //
void HashTable::printTable()
{
    
    for(int i = 0; i < tableSize; i++) {
        cout << i << "|| ";
        HashNode* curr = table[i];
        while(curr != nullptr) {
            cout << curr->key << "(";
            for(unsigned int j = 0; j < curr->commitNums.size(); j++) {
                cout << curr->commitNums.at(j) << ",";
            }
            
            if(curr->next == nullptr) {
                cout << ")";
            }
            else {
                cout << ")-->";
            }
            curr = curr->next;
        }
        cout << endl;
    }

 }

//Completed
