/********************************************
* Comp 15 - Fall 2019
* Project 2
* Elizabeth Kenneally
* 12/5/2019
* 
* Main.cpp
*
* Runs main program
*********************************************/

#include <iostream>
#include "Hash.h"
#include "FSTree.h"

using namespace std;

const string QUIT  = "@q";
const string QUIT2 = "@quit";
const string INS   = "@i";
const string INS2  = "@insensitive";
const string REG   = "R";
const string OUT   = "@f";

void get_commands (ofstream &out, Hash_table &table);

// main()
// Parameters: Command line arguments
// Returns:    Nothing
// Does:       Runs program
int main (int argc, char *argv[])
{
    string command;
    FSTree fileTree;
    ofstream outfile;
    if (argc == 3) {
        string directory;
        directory = argv[1];
        fileTree = FSTree (directory);
        outfile.open (argv[2]);
    } else {
        cerr << "Usage:  gerp directory output_file" << endl;
        return -1;
    }
    Hash_table table;
    table.index(argv[1], fileTree);
    cout << "Query? ";
    get_commands (outfile, table);
    outfile.close();
    cout << endl << "Goodbye! Thank you and have a nice day." << endl;
    
    return 0;
}

// get_commands()
// Parameters: Outfile, table instance
// Returns:    Nothing
// Does:       Gets commands from user
void get_commands(ofstream &out, Hash_table &table)
{
    string command, word, filename;
    cin >> command;
    while (command != QUIT and command != QUIT2) {
        if (command == OUT) {
            cin >> filename;
            out.close();
            ofstream new_out;
            new_out.open(filename);
            get_commands (new_out, table);
            break;
        }
        if (command == INS or command == INS2) {
            cin >> word; 
            table.search (word, out, INS);
        } else {
            table.search (command, out, REG);
        }
        cout << endl << "Query? ";
        cin >> command;
    }
}