#include "splay-list.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    // Starts with an empty song list.
    Node* root = nullptr;
    int choice;

    do {
        // Displays the main menu.
        cout << "\n===== MUSIC MANAGER =====\n";
        cout << "1. View all songs\n";
        cout << "2. Search for a song\n";
        cout << "3. Add a song\n";
        cout << "4. Play a song\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        // Perform the action selected by the user.
        switch (choice) {
            case 1:
                // Display the songs in alphabetical order.
                cout << "\nYour songs:\n";
                inOrder(root);
                break;

            case 2: {
                // Ask the user which song they want to search for.
                string song;
                cout << "Enter song title: ";
                getline(cin, song);
                // Search functionality should be here.
                break;
            }

            case 3: {
                // Add a new song to the splay list.
                string song;
                cout << "Enter song title: ";
                getline(cin, song);
                root = insert(root, song);
                cout << "Song added!\n";
                break;
            }

            case 4:
                // Audio playback functionality should be added here.
                cout << "Playback functionality goes here.\n";
                break;

            case 5:
                // Exit the menu.
                cout << "Goodbye!\n";
                break;

            default:
                // Handle menu choices that are not listed or invalid.
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    // Free the memory used by the splay tree before exiting.
    destructAll(root);

    return 0;
}