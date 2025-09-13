#include "Diary.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main(int argc, char *argv[]) {

    string date;

    if (argc == 1) {
        ifstream inputFile("pdshow_test.txt");
        
        if (!inputFile.is_open()) {
            std::cerr << "Error: Could not open file pdlist_test.txt\n";
            return 1;
        }

        // Read the first line from the file and store it as the date
        std::getline(inputFile, date);
        inputFile.close(); 
    } else if (argc == 2) {
        date = argv[1];
    } 

    Diary diary("diary.txt");

    // Call the showentry method of Diary to show the entry for the given date
    diary.showentry(date);

    return 0;
}
