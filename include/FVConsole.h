#ifndef FVCONSOLE_H
#define FVCONSOLE_H

#include <istream>
#include <ostream>
#include <string>
#include "FVCorpus.h"
#include "FVModel.h"
using namespace std;

string FormatPoem(const string& seedPhrase, const string& stitchedVerse, int wordsPerLine);
void ClearScreen(ostream& output);
int RunConsole(istream& input, ostream& output, const FVCorpus& corpus, const FVModel& model, const string& outputFolder);

#endif
