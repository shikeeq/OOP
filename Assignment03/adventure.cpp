#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Adventure {
public:
    bool princess = false; // A flag to track whether the princess has been rescued

    struct Room {
        int denote[6] = {0, 0, 0, 0, 0, 0}; // Directions: east, west, north, south, up, down
        string name; // The name of the room
        bool hasMonster = false; // Whether the room has a monster
        bool hasPrincess = false; // Whether the room contains the princess
    };

    // Constructor to initialize the rooms and set up the adventure
    Adventure() {
        srand(time(0)); // Initialize random seed based on current time
        
        // Randomly assign a room for the princess and monster
        int princessroom = rand() % 7 + 1; // Randomly assign a room for the princess (between 1 and 7)
        int monsterroom;
        do {
            monsterroom = rand() % 7 + 1; // Randomly assign a room for the monster
        } while (monsterroom == princessroom); // Ensure the monster is not in the same room as the princess

        // Setting up rooms and their connections (denote array)
        rooms[0].denote[0] = 1; // east
        rooms[0].denote[2] = 1; // south
        rooms[0].denote[4] = 1; // up
        rooms[0].name = "Lobby"; // Starting point

        rooms[1].denote[1] = 1; // west
        rooms[1].denote[2] = 1; // south
        rooms[1].name = "Library";

        rooms[2].denote[0] = 1; // east
        rooms[2].denote[3] = 1; // north
        rooms[2].name = "Dining Hall";

        rooms[3].denote[1] = 1; // west
        rooms[3].denote[3] = 1; // north
        rooms[3].denote[4] = 1; // up
        rooms[3].name = "Treasury";

        rooms[4].denote[0] = 1; // east
        rooms[4].denote[2] = 1; // south
        rooms[4].denote[5] = 1; // down
        rooms[4].name = "Ballroom"; // Second floor

        rooms[5].denote[1] = 1; // west
        rooms[5].denote[2] = 1; // south
        rooms[5].name = "Kitchen";

        rooms[6].denote[0] = 1; // east
        rooms[6].denote[3] = 1; // north
        rooms[6].name = "Altar room";

        rooms[7].denote[1] = 1; // west
        rooms[7].denote[3] = 1; // north
        rooms[7].denote[5] = 1; // down
        rooms[7].name = "Storeroom";

        // Assign the princess and monster to their rooms
        rooms[princessroom].hasPrincess = true;
        rooms[monsterroom].hasMonster = true;

        // Set the starting room to be the first room (Lobby)
        currentRoom = &rooms[0];
    }

    // Method for the player to move around the rooms
    void move() {
        cout << "The princess has been captured and imprisoned by the monsters, you need to find the princess and take her out of the castle.\nlet's go, warrior!" << endl;

        Room *p = currentRoom; // Start in the current room

        while (true) {
            // Print information about the current room
            cout << "You are in " << p->name << ". ";
            int exitCount = 0;
            cout << "There are ";
            for (int i = 0; i < 6; i++) {
                if (p->denote[i] == 1) // Count exits in the room
                    exitCount++;
            }
            cout << exitCount << " exits:";
            
            // Print available exits based on the room's connections
            if (p->denote[0] == 1) cout << " east";
            if (p->denote[1] == 1) cout << " west";
            if (p->denote[2] == 1) cout << " south";
            if (p->denote[3] == 1) cout << " north";
            if (p->denote[4] == 1) cout << " up";
            if (p->denote[5] == 1) cout << " down";

            cout << ".";
            
            // Handle movement commands
            if (exitCount > 1) {
                cout << "Enter your command (e.g., go east): ";
            } else {
                cout << "Enter your command: ";
            }

            string command;
            cin >> command; // Get the command from the player

            if (command == "go") {
                cin >> command;
                if (command == "east" && p->denote[0] == 1) {
                    if (p == &rooms[0]) p = &rooms[1];
                    else if (p == &rooms[2]) p = &rooms[3];
                    else if (p == &rooms[4]) p = &rooms[5];
                    else if (p == &rooms[6]) p = &rooms[7];
                } else if (command == "west" && p->denote[1] == 1) {
                    if (p == &rooms[1]) p = &rooms[0];
                    else if (p == &rooms[3]) p = &rooms[2];
                    else if (p == &rooms[5]) p = &rooms[4];
                    else if (p == &rooms[7]) p = &rooms[6];
                } else if (command == "south" && p->denote[2] == 1) {
                    if (p == &rooms[0]) p = &rooms[2];
                    else if (p == &rooms[1]) p = &rooms[3];
                    else if (p == &rooms[4]) p = &rooms[6];
                    else if (p == &rooms[5]) p = &rooms[7];
                } else if (command == "north" && p->denote[3] == 1) {
                    if (p == &rooms[2]) p = &rooms[0];
                    else if (p == &rooms[3]) p = &rooms[1];
                    else if (p == &rooms[6]) p = &rooms[4];
                    else if (p == &rooms[7]) p = &rooms[5];
                } else if (command == "up" && p->denote[4] == 1){
                    if (p == &rooms[0]) p = &rooms[4];
                    else if (p == &rooms[1]) p = &rooms[5];
                    else if (p == &rooms[2]) p = &rooms[6];
                    else if (p == &rooms[3]) p = &rooms[7];
                } else if (command == "down" && p->denote[5] == 1){
                    if (p == &rooms[4]) p = &rooms[0];
                    else if (p == &rooms[5]) p = &rooms[1];
                    else if (p == &rooms[6]) p = &rooms[2];
                    else if (p == &rooms[7]) p = &rooms[3];
                } else {
                    cout << "Invalid command" << endl;
                    continue;
                }
            } else {
                cout << "Invalid command" << endl;
                continue;
            }

            // Check for game-ending conditions
            if (p->hasMonster) {
                cout << "The monster! \nGame over." << endl;
                break;
            } else if (p->hasPrincess && princess == false) {
                princess = true;
                cout << "Princess: Oh my knight, you've finally come to save me!" << endl;
                cout << "         The monster is hiding in an unknown room, so we have to be careful!" << endl;
                cout << "Knight: Rest assured, my princess, I will take you out of here!" << endl;
            }

            // If the princess has been rescued and the player returns to the starting point
            if (princess == true && p == &rooms[0]) {
                cout << "Success! We finally got out of the castle!" << endl;
                break;
            }
        }
    }

private:
    Room rooms[8]; // Array to hold the rooms
    Room *currentRoom; // Pointer to the current room
};

int main() {
    Adventure game; // Create the game
    game.move(); // Start the adventure
    return 0;
}
