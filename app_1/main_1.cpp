#include <iostream>
#include "../code_1/miniGit.hpp"
#include <filesystem>
using namespace std;

/*
 * Purpose; displays a menu with options
 */
void displayMenu()
{
    cout << "Select a numerical option:" << endl;
    cout << "+=====Main Menu=========+" << endl;
    cout << " 1. init " << endl;
    cout << " 2. add " << endl;
    cout << " 3. rm " << endl;
    cout << " 4. commit " << endl;
    cout << " 5. checkout" << endl;
    cout << " 6. search" << endl;
    cout << " 7. branch" << endl;
    cout << " 8. current commit" << endl;
    cout << " 9. list branches" << endl;
    cout << " 10. list files" << endl;
    cout << " 11. diff" << endl;
    cout << " 12. status" << endl;
    cout << " 13. quit " << endl;
    cout << "+-----------------------+" << endl;
    cout << "#> ";
}
int main(int argc, char* argv[]) {
    
    displayMenu();
    int user;
    MiniGit m;
    bool initialized = false;
    
    cin >> user;
    
    while(user != 13) {
        switch (user) {
            case 1:
                {
                    m.init(5);
                    initialized = true;
                    break;
                }
            case 2:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    if(!m.checkCommit()) { //Checks that the user is in the most recent commit
                        cout << "Cannot perform function while not in the most recent commit" << endl;
                        break;
                    }
                    
                    string name;
                    cout << "Enter a file name: ";
                    cin >> name;
                    while(!std::filesystem::exists(name)) { //Checks that the given file exists
                        cout << "Please enter a valid filename: " << endl;
                        cin >> name;
                    }
                    m.add(name);
                    break;
                }
            case 3:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    if(!m.checkCommit()) { //Checks that the user is in the most recent commit
                        cout << "Cannot perform function while not in the most recent commit" << endl;
                        break;
                    }
                    
                    string remove;
                    cout << "Enter a file name: ";
                    cin >> remove;
                    m.rm(remove);
                    break;
                }
            case 4:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    if(!m.checkCommit()) { //Checks that the user is in the most recent commit
                        cout << "Cannot perform function while not in the most recent commit" << endl;
                        break;
                    }
                    
                    string commit;
                    cout << "Enter a commit message (at most 3 words): ";
                    cin.ignore();
                    getline(cin, commit);
                    
                    while(commit == "") { //Checks that the given key is non-empty
                        cout << "Please enter a non-empty commit message:" << endl;
                        getline(cin, commit);
                    }
                    
                    string commitID = m.commit(commit);
                    if(commitID != "") {
                        cout << "Commit " << commitID << " successful" << endl;
                        m.printSearchTable();
                    }
                    break;
                }
            case 5:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    
                    string answer; //Warning that current changes will be lost
                    cout << "Warning. All local changes will be lost. Continue? (Y/N)" << endl;
                    cin >> answer;
                    
                    while(answer != "N" && answer != "Y") { //Checks that the given input is either Y or N
                        cout << "Please enter a valid response" << endl;
                        cin >> answer;
                    }
                    
                    if(answer == "N") { //Option to cancel a checkout
                        break;
                    }
                    
                    
                    string commitID;
                    string branchName;
                    cout << "Enter a branch name: ";
                    cin >> branchName;
                    cout << "Enter a commit ID (or HEAD): ";
                    cin >> commitID;
                    m.checkout(branchName, commitID);
                    break;
                }
            case 6:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    
                    string search;
                    cout << "Enter a search key: ";
                    cin >> search;
                    m.search(search);
                    break;
                }
            case 7:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    
                    
                    string newBranch;
                    cout << "Enter a name for the new branch: ";
                    cin >> newBranch;
                    
                    m.branch(newBranch);
                    break;
                    
                }
            case 8:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    
                    m.printVersion();
                    break;
                }
            case 9:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    
                    m.printBranches();
                    break;
                }
            case 10:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    
                    m.printFiles();
                    break;
                }
            case 11:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    
                    if(!m.checkCommit()) { //Checks that the user is in the most recent commit
                        cout << "Cannot perform function while not in the most recent commit" << endl;
                        break;
                    }
                    
                    string compare;
                    cout << "Enter file name to compare: ";
                    cin >> compare;
                    while(!std::filesystem::exists(compare)) { //Checks that the given file exists
                        cout << "Please enter a valid filename: " << endl;
                        cin >> compare;
                    }
                    
                    m.diff(compare);
                    break;
                    
                    
                }
            case 12:
                {
                    if(!initialized) { //Checks that minigit has been initialized
                        cout << "No repository initialized" << endl;
                        break;
                    }
                    if(!m.checkCommit()) { //Checks that the user is in the most recent commit
                        cout << "Cannot perform function while not in the most recent commit" << endl;
                        break;
                    }
                    
                    m.status();
                    break;
                    
                }
                
        }
        displayMenu();
        cin >> user;
    }
                
   
    return 0;
}
//Extra components completed