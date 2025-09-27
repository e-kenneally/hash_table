/********************************************
* Comp 15 - Fall 2019
* Project 2
* Elizabeth Kenneally
* 11/18/2019
* 
* FSTreeTraversal.cpp
* 
* Declaration and implementation of program to print
* files in a directory
*********************************************/

#include <iostream>
#include "FSTree.h"

using namespace std;

const string TAB = "    ";

void print (string path, FSTree &tree);
void print_helper (string path, FSTree &tree, DirNode *root);

// main() 
// Parameters: Command line arguments
// Returns:    Nothing
// Does:       Runs printing program
int main(int argc, char *argv[])
{
    FSTree fileTree;
    if (argc == 2) {
        string directory;
        directory = argv[1];
        fileTree = FSTree (directory);
        print (argv[1], fileTree);
    } else {
        cerr << "Usage: ./treeTraversal Directory" << endl;
    }
}

// print() 
// Parameters: File path, tree instance
// Returns:    Nothing
// Does:       Calls recursive function to print
void print (string path, FSTree &tree)
{
    if (tree.isEmpty())
        return;
    DirNode *root;
    root = tree.getRoot();
    print_helper (path, tree, root);
}

// print_helper() 
// Parameters: File path, tree instance, current node
// Returns:    Nothing
// Does:       Prints each file with a full path to cout
void print_helper (string path, FSTree &tree, DirNode *current)
{
    string parent_name;
    DirNode *parent = current -> getParent();
    if (parent != nullptr)
        parent_name = parent -> getName();
    else 
        parent_name = "";
    string name = current -> getName();
    string temp_path = "";
    if (name != path)
        temp_path = path + "/";
    while (!current -> isEmpty()) {
        if (current -> hasFiles()) {
            for (int i = 0; i < current -> numFiles(); i++) {
                cout << temp_path << current -> getName()
                     << "/" << current -> getFile (i) << endl;
            } 
        } if (current -> hasSubDir()) {
            for (int j = 0; j < current -> numSubDirs(); j++) {
                print_helper (parent_name + name, tree, current -> 
                              getSubDir(j));
            } break;
        } else 
            return;
    } return;
}