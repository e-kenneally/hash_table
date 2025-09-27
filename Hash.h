/********************************************
* Comp 15 - Fall 2019
* Project 2
* Elizabeth Kenneally
* 12/5/2019
* 
* Hash.h
* 
* Class declaration for HashTable class
*********************************************/

#ifndef _HASH_H_
#define _HASH_H_

#include <iostream>
#include <fstream>
#include <functional>
#include "LinkedList.h"
#include "FSTree.h"

using namespace std;

class Hash_table {

    private:

        static const int INIT_SIZE  = 10;
        const float ALMOST_TWO      = 1.96;
        const float load_factor     = 0.75;
        const string INS            = "@i";
        const string REG            = "R";

        int CURR_SIZE;
        int NUM_STORED;
        LinkedList *table;

        void traverse_helper (string path, FSTree &tree, 
                              DirNode *current);
        void traverse_tree(string path, FSTree &tree);
        int hash_function (string key, int num);
        void insert (string key, string path, int line_counter);
        void get_words (string filename, string path);
        void expand();
        void print ();    // Helper function for debugging


    public:

        Hash_table();
        ~Hash_table();
        Hash_table (const Hash_table &source);
        Hash_table &operator=(const Hash_table &source);
        void search (string key, ostream &out, string which);
        void index (string path, FSTree &tree);

};

#endif