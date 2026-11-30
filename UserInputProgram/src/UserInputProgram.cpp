#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iterator>

using namespace std;

// Function to reverse the contents of a text file
bool reverseFile(const string& inputFile,
                 const string& outputFile) {

    ifstream input(inputFile);

    if (!input) {
        cerr << "Error opening input file." << endl;
        return false;
    }

    // Read all characters from the original file
    string content((istreambuf_iterator<char>(input)),
                   istreambuf_iterator<char>());

    input.close();

    // Reverse all characters
    reverse(content.begin(), content.end());

    // Create the reversed text file
    ofstream output(outputFile);

    if (!output) {
        cerr << "Error creating reversed file." << endl;
        return false;
    }

    output << content;
    output.close();

    if (!output) {
        cerr << "Error writing reversed file." << endl;
        return false;
    }

    return true;
}

int main() {

    const string inputFile = "CSC450_CT5_mod5.txt";
    const string outputFile = "CSC450-mod5-reverse.txt";

    string userInput;

    cout << "==================================" << endl;
    cout << "       User Input Program" << endl;
    cout << "==================================" << endl;

    // Verify that the original file exists
    ifstream original(inputFile);

    if (!original) {
        cerr << "Error: Original file not found." << endl;
        return 1;
    }

    original.close();

    // Obtain input from the user
    cout << "Enter text to append to the file: ";
    getline(cin, userInput);

    // Open the original file in append mode
    ofstream file(inputFile, ios::app);

    if (!file) {
        cerr << "Error opening text file." << endl;
        return 1;
    }

    // Append input without deleting existing data
    file << "\n" << userInput << "\n";
    file.close();

    if (!file) {
        cerr << "Error saving user input." << endl;
        return 1;
    }

    cout << "\nData appended successfully!" << endl;
    cout << "Original data has been preserved." << endl;

    // Call the reversal function
    if (reverseFile(inputFile, outputFile)) {
        cout << "File reversed successfully!" << endl;
        cout << "Output file: " << outputFile << endl;
    } else {
        return 1;
    }

    cout << "\nProgram completed successfully." << endl;

    return 0;
}
