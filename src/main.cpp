#include <cstdlib>
#include <ctime>
#include <iostream>
#include "FVConsole.h"
using namespace std;

//this function displays the project introduction
void ShowIntroduction() {
    cout << "\n";
    cout << "+----------------------------------------------------------+\n";
    cout << "|                  F R A N K E N V E R S E                 |\n";
    cout << "|             Laboratory of Algorithmic Poetry             |\n";
    cout << "+----------------------------------------------------------+\n";
    cout << "\n";
    cout << "          A literary experiment in language generation\n";
    cout << "                  CSC 103 | Final Project\n";
    cout << "\n";
}

int main() {

    ClearScreen(cout);
    ShowIntroduction();

    const string projectPath = FV_PROJECT_DIR;

    FVCorpus corpus;
    FVModel model;

    cout << " [ ... ] Training the literary model...\n";

    if (!corpus.Train(projectPath + "/corpus", model)) {
        cout << " [ERROR] Could not load the corpus.\n";
        return 1;
    }

    cout << " [ OK ] Training completed.\n";
    cout << " [ OK ] FrankenVerse is ready.\n";
    cout << "\n";

    srand(static_cast<unsigned int>(time(nullptr)));

    return RunConsole(cin, cout, corpus, model, projectPath + "/output");
}