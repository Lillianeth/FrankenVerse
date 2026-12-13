#ifndef FVMODEL_H
#define FVMODEL_H

#include <map>
#include <vector>
#include "FVBigram.h"
using namespace std;

class FVModel {
private:
	//each word has its own vector of possible next words
	map<string, vector<FVBigram>> verseNetwork;

	int FindBond(const vector<FVBigram>& wordBonds, const string& linkedWord) const;

public:
	void RegisterBond(const string& originWord, const string& linkedWord, const string& punctuation = "");
	const vector<FVBigram>* GetWordBonds(const string& originWord) const;
};

#endif
