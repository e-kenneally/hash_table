//
//
//

#include <iostream>
#include <functional>
#include <sstream>
#include <fstream>
#include <vector>
#include "LinkedList.h"

using namespace std;

LinkedList::LinkedList()
{
    front = nullptr;
}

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

void LinkedList::insert_node (string filename, string word_ins, 
                              string word, int line_num)
{
    Node *new_node = new Node;
    new_node -> file = filename;
    Word = word_ins;
    Line_struct line;
    if (word_ins != word)
        line.word = word;
    else 
        line.word = "";
    line.line = line_num;
    new_node -> lines.push_back(line);
    if (front == nullptr) {
        new_node -> next = nullptr;
    } else {
        new_node -> next = front;
       
    }
    front = new_node;
}

string LinkedList::return_word ()
{
    return Word;
}

int LinkedList::return_lines ()
{
    return front -> lines.size();
}

void LinkedList::insert_line (int number, string key) 
{
    string check = key;
    int length = key.length();
    for (int i = 0; i < length; i++) {
        check[i] = tolower(key[i]);
    } 
    if (front != nullptr) {
        Line_struct line = front -> lines.back();
        if (!front -> lines.empty() and line.line == number and line.word == key) {
            return;  
        } else {
            line.line = number;
            if (key != check)
                line.word = key;
            else 
                line.word = "";
            front -> lines.push_back(line);
        }
    } else {
        return;
    }
}

string LinkedList::return_file ()
{
    if (front != nullptr)
        return front -> file;
    else 
        return "";
} 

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

bool LinkedList::is_empty()
{
    if (front == nullptr)
        return true;
    return false;
}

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
                number = current -> lines[i].line;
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

void LinkedList::print_paths_sens (string key, ostream &out) 
{
    Node *current = front;
    Node *next;
    bool found = false;
    string line, word;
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
                number = current -> lines[i].line;
                word = current -> lines[i].word;
                if (word == key) {
                    for (int j = 0; j < number; j++) {
                        getline(infile, line);
                    } infile.clear();
                    infile.seekg(0);
                    out << current -> file << ":" << number << ": " 
                    << line << endl;
                    found = true;
                }
            } next = current -> next;
            current = next;
        } 
        infile.close(); 
    } if (!found)
            out << key << " Not Found. Try with @insensitive or @i." << endl;
}