#include <string>
#include "corpus.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <string>

using namespace std;

string readFile(const string& filepath) {
    ifstream file(filepath);
    if (!file.is_open()) {
        cout << "Error opening file: " << filepath << endl;
        return "";
    }
    string content = "";
    char ch;
    while (file.get(ch)) {
        if (isalnum(static_cast<unsigned char>(ch)) || isspace(static_cast<unsigned char>(ch))) {
            content += ch;
        }
    }
    file.close();
    return content;
}



