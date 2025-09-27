/********************************************
* Comp 15 - Fall 2019
* Project 2
* Elizabeth Kenneally
* 12/5/2019
* 
* Hash.cpp
* 
* Class implementation for the HashTable class
*********************************************/

#include <iostream>
#include <functional>
#include <sstream>
#include <fstream>
#include "Hash.h"

using namespace std;

// Constructor
Hash_table::Hash_table ()
{
    CURR_SIZE = INIT_SIZE;
    NUM_STORED = 0;
    table = new LinkedList [INIT_SIZE];
    for (int i = 0; i < INIT_SIZE; i++) {
        table[i].delete_list();
    }
}

// Destructor
Hash_table::~Hash_table()
{
    for (int i = 0; i < CURR_SIZE; i++) {
        table[i] . delete_list();
    } delete [] table;
}

// Copy constructor
// Parameters: Source table to be copied
// Returns:    Nothing
// Does:       Calls function to deep copy table
Hash_table::Hash_table (const Hash_table &source)  
{
    for (int i = 0; i < CURR_SIZE; i++) {
        table[i] . copy_list(source.table[i]);
    }

}

// Assignment overload 
// Parameters: source table to be copied
// Returns:    Pointer to instance of class function was called from
// Does:       Deletes old instance and copies new instance into old instance
Hash_table &Hash_table::operator=(const Hash_table &source)  
{
    if (this != &source) {
        for (int i = 0; i < CURR_SIZE; i++) {
            table[i] . delete_list();
        } delete [] table;
        for (int i = 0; i < CURR_SIZE; i++) {
            table[i] . copy_list(source.table[i]);
        }
    }
    return *this;
}

// insert()
// Parameters: Word to insert, word's path, and line number
// Returns:    Nothing
// Does:       Inserts nodes or lines into hash table
void Hash_table::insert (string key, string path, int line_counter)
{
    int length = key.length();
    string sens_key = key;
    for (int i = 0; i < length; i++) {
        key[i] = tolower(key[i]);
    } 
    if (NUM_STORED / CURR_SIZE >= load_factor)
        expand();
    int index = hash_function (key, 0);
    if (table [index].is_empty())
        table [index].insert_node (path, key, line_counter);
    else if (table[index].return_word() == key) {

        if (table[index].return_file () == path)
            table[index].insert_line(line_counter);
        else
            table[index].insert_node (path, key, line_counter);
    } else {
        int i = 0; 
        while (table[hash_function(key, i)].return_word() != key) {
            if (table[hash_function(key, i)].is_empty())
                break;
            else 
                i++;
        } table[hash_function(key, i)].insert_node (path, key, 
               line_counter);
    }
    NUM_STORED++;
}

// search()
// Parameters: Word to find, output file, helper string for case specificity
// Returns:    Nothing
// Does:       Searches for word in hash table 
void Hash_table::search (string key, ostream &out, string which)
{
    string new_key = table[0].stripNonAlphaNum (key);
    int search = 0;
    bool found = false;
    string sens_key = new_key;
    int length = new_key.length();
    for (int i = 0; i < length; i++) {
        new_key[i] = tolower(new_key[i]);
    } while (!table[hash_function(new_key, search)].is_empty()) {
        if (table[hash_function(new_key, search)].return_word() == new_key) {
            found = true;
            break;
        } search++;
    } if (found) {
        if (which == INS)
            table[hash_function(new_key, search)].print_paths(out);
        else 
            table[hash_function(new_key, search)].print_paths_sens(sens_key, 
                                                                   out);
    } else {
        if (which == INS)
            out << sens_key << " Not Found." << endl;
        else 
            out << sens_key << " Not Found. Try with @insensitive or @i." 
                << endl;
    }
}

// hash_function()
// Parameters: Word to hash, number to increment to avoid collisions
// Returns:    Index of word in hash table
// Does:       Computes large number from word and converts to index
int Hash_table::hash_function(string key, int num)
{
    int length = key.length();
    for (int i = 0; i < length; i++) {
        key[i] = tolower(key[i]);
    } 
    int big_num = hash <string>{}(key);
    if (big_num < 0)
        big_num *= -1;
    return (big_num + num) % CURR_SIZE; 
    
}

// expand()
// Parameters: None
// Returns:    Nothing
// Does:       Creates new table and re-hashes existing elements
void Hash_table::expand()
{
    int temp = CURR_SIZE;
    CURR_SIZE = CURR_SIZE * ALMOST_TWO;
    LinkedList *aux = table;
    table = new LinkedList [CURR_SIZE];
    for (int i = 0; i < CURR_SIZE; i++) {
        table[i].delete_list();
    }
    for (int i = 0; i < temp; i++) {
        string key = aux[i].return_word();
        int search = 0;
        while (!table[hash_function(key, search)].is_empty()) {
            search++;
        }
        table[hash_function(key, search)].copy_list (aux[i]);
    } for (int i = 0; i < temp; i++) {
        aux[i].delete_list();
    } delete [] aux;
}

// traverse_tree()
// Parameters: File path and instance of file tree
// Returns:    Nothing
// Does:       Calls helper function to get files from tree
void Hash_table::traverse_tree (string path, FSTree &tree)
{
    if (tree.isEmpty())
        return;
    DirNode *root;
    root = tree.getRoot();
    traverse_helper (path, tree, root);
}

// traverse_helper()
// Parameters: File path, tree instance, pointer to current node
// Returns:    Nothing
// Does:       Traverses tree and calls function to get words and
//             inserts words into hash table
void Hash_table::traverse_helper (string path, FSTree &tree, 
                                  DirNode *current)
{
    string name = current -> getName();
    string temp_path = path;
    if (name != path)
        temp_path = path + "/" + name;
    while (!current -> isEmpty()) {
        if (current -> hasFiles()) {
            for (int i = 0; i < current -> numFiles(); i++) {
                get_words (current -> getFile(i), temp_path);
            } 
        } if (current -> hasSubDir()) {
            for (int j = 0; j < current -> numSubDirs(); j++) {
                traverse_helper (temp_path, tree, current -> 
                              getSubDir(j));
            } break;
        } else 
            return;
    } return;
}

// get_words()
// Parameters: Name of file, file path of file
// Returns:    Nothing
// Does:       Opens file and inserts words into hash table
void Hash_table::get_words (string filename, string path)
{
    path = path + "/" + filename;
    ifstream input;
    input.open (path);
    string line, word;
    int line_counter = 0;
    while (!input.eof()) {
        getline (input, line);
        line_counter++;
        istringstream ss (line);
        ss.clear();
        while (ss >> word) {
            string new_word = table[0].stripNonAlphaNum (word);
            if (new_word.length() != 0) 
                insert (new_word, path, line_counter);
        } 
    } input.close();
}

// Helper function for debugging with small files
void Hash_table::print ()
{
    for (int i = 0; i < CURR_SIZE; i++) {
        if (table[i].is_empty())
            cerr << "[" << i << "]: " << endl;
        else 
            cerr << "[" << i << "]: " << table[i].return_word() << endl;
    }
}

// index()
// Parameters: File path, instance of file tree
// Returns:    Nothing
// Does:       Calls private function to begin indexing
void Hash_table::index (string path, FSTree &tree)
{
    traverse_tree (path, tree);
}