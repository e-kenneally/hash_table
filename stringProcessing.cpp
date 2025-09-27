/********************************************
* Comp 15 - Fall 2019
* Project 2
* Elizabeth Kenneally
* 11/18/2019
* 
* stringProcessing.cpp
* 
* Implements string processing functions
*********************************************/

#include <iostream>
#include "stringProcessing.h"

using namespace std;

const char EMPTY = '\0';

// Helper function
string trim_helper (string input, int recurse);

// main() 
// Parameters: None
// Returns:    Nothing
// Does:       Calls function and prints stripped string to cout
int main()
{
    string input;
    cin >> input;
    cout << stripNonAlphaNum (input) << endl;

    return 0;
}

// stripNonAlphaNum() 
// Parameters: Input string
// Returns:    String with corrected input
// Does:       Calls recursive function to trim string
string stripNonAlphaNum (string input) 
{
    int recurse = 1;
    return trim_helper (input, recurse);
}

// Trim_helper() 
// Parameters: Input string and integer to stop recursion
// Returns:    Trimmed string
// Does:       Trims non alphanumeric characters off of end of string
string trim_helper (string input, int recurse)
{
    int length = input.length();
    char front = input[0];
    char end = input[length - 1];
    if (((front >= 'A' and front <= 'Z') or (front >= 'a' and front <= 'z') or
          (front >= '0' and front <= '9')) and ((end >= 'A' and end <= 'Z') or 
          (end >= 'a' and end <= 'z'))) 
        return input;
    for (int i = 0; i < length; i++) {
        char c = input[i];
        if ((c >= 'A' and c <= 'Z') or (c >= 'a' and c <= 'z') or (c >= '0'
             and c <= '9')) {
            break;
        } else {
            input[i] = EMPTY;
        }
    } string reversed = "";
    length = input.length();
    for (int i = length - 1; i > -1; i--) {
        reversed += input [i];
    } if (recurse > 0)
        return trim_helper (reversed, recurse - 1);
    return reversed;
}