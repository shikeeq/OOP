#include "Diary.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main(int argc, char *argv[]) {

    string date;

    // Check if no command-line argument is provided
    if (argc == 1) {

        ifstream inputFile("pdremove_test.txt");
        

        if (!inputFile.is_open()) {
            cerr << "Error: Could not open file pdlist_test.txt\n";
            return 1;
        }

        // Read the date from the first line of the file
        getline(inputFile, date);
        inputFile.close(); 
    } else if (argc == 2) {
        // If a date is passed via command-line argument, use it
        date = argv[1];
    } 

    Diary diary("diary.txt");

    // Call the removeentry method of Diary to remove the entry for the given date
    diary.removeentry(date);

    return 0;
}
