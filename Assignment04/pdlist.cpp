#include "Diary.h"  
#include <iostream>  
#include <fstream>   
#include <string>    
using namespace std; 

int main(int argc, char *argv[]) {

    Diary diary("diary.txt");

    string startDate, endDate;

    if (argc == 1) {

        ifstream inputFile("pdlist_test.txt");
        
 
        if (!inputFile.is_open()) {
            cerr << "Error: Could not open file pdlist_test.txt\n"; 
            return 1; 
        }

        // Read the first line from the file as the start date
        getline(inputFile, startDate);
        
        // Read the second line from the file as the end date
        getline(inputFile, endDate);

        // Close the file after reading the date range
        inputFile.close();
    }

    // Call the listentries method of Diary to list entries between the start and end date
    diary.listentries(startDate, endDate);

    return 0; 
}
