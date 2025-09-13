#ifndef DIARY_H
#define DIARY_H
#include<iostream>
#include<fstream>
#include<string>
#include<sstream>
#include<cmath>
#include<map>
#include<vector>
using namespace std;

// DiaryEntry represents a single diary entry with a date and content
class DiaryEntry{
public:
    string date;    // The date of the entry
    string content; // The content of the entry
    DiaryEntry() : date(), content() {}
    DiaryEntry(string date, string content) : date(date), content(content) {}

    // Print the entry to the console in the format: "date: content"
    void print() const {
        cout << date << ": " << content << endl;
    }
};

// Diary manages a collection of DiaryEntry objects, stored by date
class Diary{
private:
    map<string, DiaryEntry> entries;
    string filename; 

    // Read entries from the file into the entries map
    void readentry() {
        string content;
        string date;
        string line;
        bool readingcontent = false;
        ifstream file(filename);

        // Process each line from the file
        while(getline(file, line)) {
            if(line == ".") {  // End of an entry
                entries[date] = DiaryEntry(date, content);  // Store the entry
                readingcontent = false;
                content.clear();  // Clear the content for the next entry
            }
            else if(readingcontent) {
                content = line + "\n" + content;  // Accumulate content for the current entry
            }
            else {
                date = line;  // The first line is the date
                readingcontent = true;
            }
        }
    }

    // Save all diary entries to the file
    void saveentry() {
        ofstream file(filename);
        for(const auto &entry : entries) {
            file << entry.first << "\n" << entry.second.content << "." << endl;  // Write each entry to the file
        }
    }

public:
    // Constructor that initializes the filename and reads existing entries from the file
    Diary(string filename) : filename(filename) {
        readentry();
    }

    // Add a new entry to the diary
    void addentry(DiaryEntry &entry) {
        entries[entry.date] = entry;  // Add the entry to the map
        saveentry();  // Save the updated entries to the file
    }

    // List all entries, optionally filtered by a date range
    void listentries(const string &StartDate = "", const string &EndDate = "") {
        bool isempty = true;
        for(const auto &entry : entries) {
            // If no date range is specified, or the entry is within the date range
            if((StartDate.empty() && EndDate.empty()) || (entry.first >= StartDate && entry.first <= EndDate)) {
                entry.second.print();  // Print the entry
                isempty = false;
            }
        }
        if(isempty)
            cout << "No entries found." << endl;  // Message when no entries match the criteria
    }

    // Show a specific entry by its date
    void showentry(const string &date) {
        if(entries.find(date) != entries.end()) {
            entries[date].print();  // Print the entry if found
        }
        else {
            cout << "No entry found for the given date." << endl;  // Message when no entry is found for the date
        }
    }

    // Remove an entry by its date
    void removeentry(const string &date) {
        if(entries.erase(date)) {  // If the entry is found and removed
            cout << "Entry removed successfully." << endl;
            saveentry();  // Save the updated diary to the file
        }
        else {
            cout << "No entry found for the given date." << endl;  // Message when no entry is found to remove
        }
    }
};

#endif  // End of the DIARY_H header file
