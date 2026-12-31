/*
 * UserInputProgram.cpp
 *
 *  Created on: Dec 30, 2026
 *      Author: Zeb Bowsher
 */

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <sstream>

using namespace std;

// Reverses all characters from sourceFile and writes the result to destFile
void reverseFileContents(const string& sourceFile, const string& destFile) {
    ifstream inFile(sourceFile);
    if (!inFile.is_open()) {
        cerr << "Error: Could not open " << sourceFile << " for reading." << endl;
        return;
    }

    // Read the entire file into a string (preserves spaces and newlines)
    stringstream buffer;
    buffer << inFile.rdbuf();
    string fileContents = buffer.str();
    inFile.close();

    // Reverse every character in the file content
    reverse(fileContents.begin(), fileContents.end());

    // Write the reversed content to the output file
    ofstream outFile(destFile);
    if (!outFile.is_open()) {
        cerr << "Error: Could not open " << destFile << " for writing." << endl;
        return;
    }

    outFile << fileContents;
    outFile.close();
}

int main() {
    const string inputFileName = "CSC450_CT5_mod5.txt";
    const string reverseFileName = "CSC450-mod5-reverse.txt";
    string userInput;

    // Prompt the user for input
    cout << "Enter the text to append to " << inputFileName << ": ";
    getline(cin, userInput);

    // Open file in append mode (ios::app) so existing data is preserved
    ofstream appendFile(inputFileName, ios::app);
    if (!appendFile.is_open()) {
        cerr << "Error: Could not open " << inputFileName << " for appending." << endl;
        return 1;
    }

    // Append user input on a new line
    appendFile << "\n" << userInput;
    appendFile.close();

    cout << "\nSuccessfully appended your input to " << inputFileName << "." << endl;

    // Reverse all characters in CSC450_CT5_mod5.txt and save to CSC450-mod5-reverse.txt
    reverseFileContents(inputFileName, reverseFileName);

    cout << "Successfully reversed all characters and saved to " << reverseFileName << "." << endl;

    return 0;
}
