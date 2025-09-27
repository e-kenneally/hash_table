/********************************************
* Comp 15 - Fall 2019
* Project 2
* Elizabeth Kenneally
* 12/5/2019
* 
* LinkedList.h
* 
* Class declaration for the LinkedList class
*********************************************/


#ifndef _LINKEDLIST_H_
#define _LINKEDLIST_H_

#include <iostream>
#include <functional>
#include <vector>

using namespace std;

class LinkedList {

private:

    struct Node {
        string file;
        vector <int> lines;
        Node *next;
    };

    Node *front;
    string Word;

    bool paths_helper (Node *current, istream &infile, bool found,
                         string key, ostream &out);
    string trim_helper (string input, int recurse);

public:

    LinkedList();
    ~LinkedList();
    LinkedList (LinkedList &source);
    LinkedList &operator=(LinkedList &source);
    void insert_node (string filename, string word_ins, int num);
    int return_lines ();
    string return_word ();
    void insert_line (int line);
    string return_file ();
    void delete_list ();
    void copy_list (LinkedList &source);
    bool is_empty ();
    void print_paths (ostream &out);
    void print_paths_sens (string key, ostream &out);
    string stripNonAlphaNum (string input);
};


#endif