#include "splay-list.cpp"
#include <filesystem>
#include <taglib/id3v1tag.h>
#include <taglib/fileref.h>
namespace fs = std::filesystem;

int main(){
    // variables
    string path = "library/";
    string file_str;
    TagLib::ID3v1::Tag tags;

    int i = 0;
    Node* root = nullptr;

    // find all mp3 files in library and put them in a list
    for (const auto & entry : fs::directory_iterator(path)) {
        file_str = entry.path();
        TagLib::FileRef file_taglib(file_str.c_str());
        string title = file_taglib.tag()->title().toCString();
        root = insert(root, title, file_str);
        i++;
    }

    // play songs starting with first node
    playAll(root);

    destructAll(root);
    return 0;
}
