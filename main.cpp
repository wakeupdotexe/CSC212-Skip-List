
#include "splay-list.h"
#include <iostream>
#include <filesystem>
#include <string>
#include <limits>

using namespace std;
namespace fs = std::filesystem;

// Displays the available music library options.
void displayMenu() {
    cout << "\n========== MUSIC LIBRARY ==========\n";
    cout << "1. Load music folder\n";
    cout << "2. Display all songs\n";
    cout << "3. Search for a song\n";
    cout << "4. Display tree structure\n";
    cout << "5. Exit\n";
    cout << "===================================\n";
    cout << "Enter your choice: ";
}

int main() {
    Node* root = nullptr;
    int choice = 0;

    // Continue displaying the menu until the user exits.
    while (choice != 5) {
        displayMenu();

        // Make sure the user enters a number.
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

            // Load MP3 files from a folder into the splay-tree.
            case 1: {
                string folderPath;

                cout << "Enter the music folder path: ";
                getline(cin, folderPath);

                fs::path musicFolder = fs::absolute(folderPath);

                if (!fs::exists(musicFolder) ||
                    !fs::is_directory(musicFolder)) {
                    cout << "Invalid folder path.\n";
                } else {
                    root = insertFiles(musicFolder, root);
                    cout << "Music folder loaded successfully!\n";
                }

                break;
            }

            // Display all songs alphabetically.
            case 2:
                if (root == nullptr) {
                    cout << "Your music library is empty.\n";
                } else {
                    cout << "\n========== YOUR SONGS ==========\n";
                    inOrder(root);
                }
                break;

            // Search for a song by its title.
            case 3: {
                if (root == nullptr) {
                    cout << "Your music library is empty.\n";
                    break;
                }

                string songTitle;

                cout << "Enter the song title: ";
                getline(cin, songTitle);

                Node* result = search(root, songTitle);

                if (result == nullptr) {
                    cout << "Song not found.\n";
                } else {
                    cout << "\nSong found!\n";
                    cout << "Title: " << result->name << '\n';
                    cout << "File location: " << result->file << '\n';
                }

                break;
            }

            // Display the parent-child relationships in the tree.
            case 4:
                if (root == nullptr) {
                    cout << "Your music library is empty.\n";
                } else {
                    cout << "\n========== TREE STRUCTURE ==========\n";
                    printTree(root);
                }
                break;

            // Free allocated memory and exit.
            case 5:
                cout << "Closing music library...\n";

                if (root != nullptr) {
                    destructAll(root);
                    root = nullptr;
                }

                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice. Please select 1-5.\n";
                break;
        }
    }

    return 0;
}
