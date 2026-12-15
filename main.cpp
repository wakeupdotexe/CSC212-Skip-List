#include "splay-list.cpp"
#include <filesystem>
namespace fs = std::filesystem;

int main(){
    //set the playback device
    //sf::PlaybackDevice.setDevice(sf::PlaybackDevice.getDefaultDevice())

    // variables
    string path = "library/";
    int i = 0;
    Node* root = nullptr;
    // until I implement taglib, names are hard-coded:
    string names[] = {
        "AZAB",
	    "He's Only Sleeping,",
		"skeleton dance",
		"Flower Graveyard",
		"Zaelstrorq"
    };

    // find all mp3 files in library and put them in a list
    for (const auto & entry : fs::directory_iterator(path)) {
        root = insert(root, names[i], entry.path());
        i++;
    }

    // play songs starting with first node
    playAll(root);

    destructAll(root);
    return 0;
}