# CSCI 2275 – Data Structures - Final Project
Authors: Zane Perry


This program serves as a mini implementation of a Version Control System (modelled after Git)

The main function utilizes a menu interface for the user to interact with
The menu interface has 7 possible actions:


1 - Init

This option initializes a new minigit directory within the current directory to store all files

It also creates the first node of a Doubly-Linked List to store the files of each commit and makes it the head of a "master" branch node of a SLL to store all branches
Each Branch in the SLL stores the branch name, number of commits, the head commit node, a pointer to the next branch, and a unique search hash table
Each DLL Node stores the commitID, a message to store the commit (initialized to ""), a pointer to the previous and next BranchNode,
as well as a pointer to the head of a Singly-Linked List of FileNodes to store all of the files in the current commit

Finally, this function initializes a hashtable of size 5 to store the commit messages of each commit, as well as their ID numbers
(Hash Table explained in more detail later)

No other options except for quit (13) can be chosen until the program has been initialized

2 - Add

This option takes a file name from the user and

1: Checks whether the file exists in the current directory
2: If the file exists, checks the current SLL to see if the file already exists in the commit
3: If the file has not already been added, creates a new FileNode* with the info of the given file and adds it to the current SLL


3 - Rm

This option takes a file name from the user and

1: Checks whether the file exists in the SLL for the current commit
2: If found, deletes the FileNode from the SLL (not from the minigit directory)

4 - Commit

This option takes a commit message from the user and

1: Checks that the given message has not already been assigned to a different commit in the DLL
2: Checks that the given message is no more than 3 words long
3: Checks the current SLL to find files that have been added or changed from previous commits
4: If no changes have been made, nothing happens and the commit is cancelled
5: If a new file has been added to the SLL, it is copied into the minigit repository
6: If a file has been changed, the version of the file is updated and added to the minigit repository
7: Each word in the commit message (separated by a space) are added into the search hash table
8: A new BranchNode is created in the DLL with an incremented CommitID and the current SLL is (deep) copied into the new DLL Node
9: The total number of commits is updated in the program


5 - Checkout

This option takes a branchName and commitID from the user and

1: Warns the user that any uncommitted changes will be lost
2: Checks that the given ID is valid and within the range of the DLL, and that the branchName is an existing branch
3: Traverses the DLL to find the BranchNode with the given commitID (if user inputs HEAD, the most recent commitID)
4: Sets the current BranchNode (commit) to the given ID and the currentBranch to the given branch
5: Overwrites all of the existing files with the file versions from the given commit/branch

Note: the add, remove, commit, diff, and status options are disabled when the current commit is not the most recent version


6 - Search

This option takes a search key from the user and

1: Searches the hash table for the given key
2: Returns the commitID numbers with messages that match the given key



7 - Branch

This option takes a branch name from the user and

1: Checks whether a branch already exists with that name
2: Creates a new branch and initializes the head to a new commit node with a (deep) copy of the previous file SLL
3: Puts this branch at the end of the branch SLL
4: Sets this branch as the current branch and the head commit as the current commit


8 - current commit

This option prints the current branch and commitID that the user is in


9 - list branches

This option prints all of the created branches and the number of commits they have


10 - list files

This option prints all of the files loaded in the current commit SLL


11 - diff

This option takes in a file name from the user and

1: Checks whether that file exists in the current directory and most recent commit
2: Searches the corresponding file in the minigit repository(from the most recent commit) to find the first different line
3: Prints out the first difference between the files and what line it occurs on


12 - status

This option prints all of the current files that have changes from the files stored in the minigit repository (from the most recent commit)




13 - Quit

This option terminates the program and calls the destructors for the entire DLL/SLL structure as well as the hash table





Hash Function

This structure stores commit keys inputted by the user in the above program with the ability to:

Add an item - takes in a key and calculates an index based on the hash function.
              If the key has already been added to the table, the list of commits stored by each key is updated with the given commitID
              If the key has not been added to the table, a new HashNode is added to the table and the current commitID is added to the list
              
Search for an item - takes a search key and calculates the target index based on the hash function
                     the SLL at that index is then searched for the search key
                     If the key is found, the list of commits for that key are printed out
                     
Print the entire table - Each row of the hash table is printed out as well as the SLL of commit keys stored in that index



EXTRA FUNCTIONALITY/UPDATES