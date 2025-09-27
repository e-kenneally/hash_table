/********************************************
* Comp 15 - Fall 2019
* Project 2
* Elizabeth Kenneally
* 12/5/2019
* 
* LinkedList.cpp
*
* Linked List implementation
*********************************************/

#include <iostream>
#include <functional>
#include <sstream>
#include <fstream>
#include <vector>
#include "LinkedList.h"

using namespace std;

// Constructor
LinkedList::LinkedList()
{
    front = nullptr;
}

// Destructor
LinkedList::~LinkedList()
{
    Node *current = front;
    while (current != nullptr) {
        Node *next = current -> next;
        current -> lines.clear();
        delete current;
        current = next;
    }
}

// Copy constructor
// Parameters: Source list to be copied
// Returns:    Nothing
// Does:       Calls function to deep copy LL
LinkedList::LinkedList (LinkedList &source) 
{
    if (source.is_empty())
        return;
    Node *temp_head = new Node;
    Node *current = temp_head;
    Node *other_current = source.front;
    while (other_current != nullptr) {
        current -> next = new Node;
        current = current -> next;
        current -> file = other_current -> file;
        current -> lines = other_current -> lines;
        current -> next = nullptr;
    } front = temp_head -> next;
    delete temp_head;
}

// Assignment overload 
// Parameters: Source list to be copied
// Returns:    Pointer to instance of class function was called from
// Does:       Deletes old instance and copies new instance into old instance
LinkedList &LinkedList::operator=(LinkedList &source)
{
    if (this != &source) {
        if (source.is_empty())
            front = nullptr;
        else {
            this -> delete_list();
            this -> copy_list(source);
        }
    } return *this;
}

// insert_node() 
// Parameters: Filename, lowercase word, line number
// Returns:    Nothing
// Does:       Inserts new node into list
void LinkedList::insert_node (string filename, string word_ins, 
                              int line_num)
{
    Node *new_node = new Node;
    new_node -> file = filename;
    Word = word_ins;
    new_node -> lines.push_back(line_num);
    if (front == nullptr) {
        new_node -> next = nullptr;
    } else {
        new_node -> next = front;
       
    }
    front = new_node;
}

// return_word()
// Parameters: None
// Returns:    String word
// Does:       Returns word stored in LL
string LinkedList::return_word ()
{
    return Word;
}

// return_lines()
// Parameters: None
// Returns:    Number of lines in most recent file that
//             the word appears on
// Does:       Returns number of lines
int LinkedList::return_lines ()
{
    return front -> lines.size();
}

// insert_line()
// Parameters: Line number
// Returns:    Nothing
// Does:       Inserts line number into most recent file node
void LinkedList::insert_line (int number) 
{
    if (front != nullptr) {
        if (!front -> lines.empty() and front -> lines.back() == number) {
            return;  
        } else {
            front -> lines.push_back(number);
        }
    } else {
        return;
    }
}

// return_file()
// Parameters: None
// Returns:    Filename
// Does:       Returns file path of most recent file
string LinkedList::return_file ()
{
    if (front != nullptr)
        return front -> file;
    else 
        return "";
} 

// delete_list()
// Parameters: None
// Returns:    Nothing
// Does:       Deletes linked list
void LinkedList::delete_list ()
{
    Node *current = front;
    Node *next;
    if (front == nullptr)
        return;
    while (current != nullptr) {
        next = current -> next;
        delete current;
        current = next;
    } front = nullptr;
}

// copy_list()
// Parameters: Source class instance
// Returns:    Nothing
// Does:       Deep copies given list into current list
void LinkedList::copy_list (LinkedList &source)
{
    Node *current = source.front;
    if (source.front == nullptr) {
        front = nullptr;
        return;
    }
    Node *copy = new Node;
    copy -> file = source.front -> file;
    copy -> lines = source.front -> lines;
    copy -> next = source.front -> next;
    front = copy;
    Word = source.Word;
    current = current -> next;
    while (current != nullptr) {
        copy = copy -> next = new Node;
        copy -> file = current -> file;
        copy -> lines = current -> lines;
        copy -> next = current -> next;
        current = current -> next;
    }
}

// is_empty()
// Parameters: None
// Returns:    Bool
// Does:       Returns if list is empty or not
bool LinkedList::is_empty()
{
    if (front == nullptr)
        return true;
    return false;
}

// print_paths()
// Parameters: Output stream
// Returns:    Nothing
// Does:       Prints all paths in list
void LinkedList::print_paths (ostream &out)
{
    Node *current = front;
    Node *next;
    string line;
    int number = 0;
    ifstream infile;
    while (current != nullptr) {
        infile.open(current -> file);
        int size = current -> lines.size();
        if (size == 0) {
            next = current -> next;
            current = next;
        } else {
            for (int i = 0; i < size; i++) {
                number = current -> lines.at(i);
                for (int j = 0; j < number; j++) {
                    getline(infile, line);
                } infile.clear();
                infile.seekg(0);
                out << current -> file << ":" << number << ": " 
                    << line << endl;
            } next = current -> next;
            current = next;
        } infile.close(); 
    } 
}

// print_paths_sens()
// Parameters: Word, output stream
// Returns:    Nothing
// Does:       Prints paths that match given word
void LinkedList::print_paths_sens (string key, ostream &out) 
{
    Node *current = front;
    Node *next;
    bool found = false;
    ifstream infile;
    while (current != nullptr) {
        infile.open(current -> file);
        int size = current -> lines.size();
        if (size == 0) {
            next = current -> next;
            current = next;
        } else {
            found = paths_helper (current, infile, found, key, out);
            next = current -> next;
            current = next;
        } infile.close(); 
    } if (!found)
            out << key << " Not Found. Try with @insensitive or @i." << endl;
}

// paths_helper()
// Parameters: current Node, input stream, bool value, word, and output stream
// Returns:    Boolean if found
// Does:       Checks if words match given word and prints paths
bool LinkedList::paths_helper (Node *current, istream &infile, bool found, 
                               string key, ostream &out)
{
    string line, word;
    int size = current -> lines.size();
    int number = 0;
    for (int i = 0; i < size; i++) {
        number = current -> lines.at(i);
        for (int j = 0; j < number; j++) {
            getline(infile, line);
        } infile.clear();
        infile.seekg(0);
        istringstream ss (line);
        ss.clear();
        while (ss >> word) {
            word = stripNonAlphaNum (word);
            if (word == key) {
                found = true;
                out << current -> file << ":" << number << ": " 
                    << line << endl;
                break;
            }  
        } 
    } return found;
}

// stripNonAlphaNum() 
// Parameters: Input string
// Returns:    String with corrected input
// Does:       Calls recursive function to trim string
string LinkedList::stripNonAlphaNum (string input) 
{
    int recurse = 1;
    return trim_helper (input, recurse);
}

// Trim_helper() 
// Parameters: Input string and integer to stop recursion
// Returns:    Trimmed string
// Does:       Trims non alphanumeric characters off of end of string
string LinkedList::trim_helper (string input, int recurse)
{
    int length = input.length();
    char frontt = input[0];
    string reversed;
    char end = input[length - 1];
    if (((frontt >= 'A' and frontt <= 'Z') or (frontt >= 'a' and frontt <= 'z')
          or (frontt >= '0' and frontt <= '9')) and ((end >= 'A' and end <=
               'Z') or (end >= 'a' and end <= 'z'))) {
        if (recurse == 0) {
            for (int i = length - 1; i > -1; i--) {
                reversed += input [i];
            } return reversed;
        } return input;
    } for (int i = 0; i < length; i++) {
        char c = input[0];
        if ((c >= 'A' and c <= 'Z') or (c >= 'a' and c <= 'z') or (c >= '0'
            and c <= '9')) {
            break;
        } else {
            input.erase(input.begin() + 0);
        }
    } length = input.length();
    for (int i = length - 1; i > -1; i--) {
        reversed += input [i];
    } if (recurse > 0)
        return trim_helper (reversed, recurse - 1);
    return reversed;
}