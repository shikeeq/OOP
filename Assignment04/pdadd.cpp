#include "Diary.h"  
#include <fstream>  
using namespace std; 

int main() {

    Diary diary("diary.txt");
    ifstream inputFile("pdadd_test.txt");


    if (!inputFile.is_open()) {
        cerr << "Failed to open file pdadd_test.txt" << endl;
        return 1; 
    }

    string date;
    string content;
    string line;

    // Read the first line of the file to get the date
    if (getline(inputFile, date)) {
        // Use a while loop to read the remaining content until a "." is encountered
        while (getline(inputFile, line)) {
            if (line == ".")  // If the line is ".", stop reading further content
                break;
            content += line + "\n";  // Append each line of content to the 'content' string, adding a newline after each line
        }
    }

    // Create a DiaryEntry object, passing in the date and content
    DiaryEntry entry(date, content);

    // Use the diary object to add the new entry to the diary file
    diary.addentry(entry);

    cout << "Entry added successfully!" << std::endl;
    inputFile.close();
    return 0;  
}
