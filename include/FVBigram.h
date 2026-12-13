#ifndef FVBIGRAM_H
#define FVBIGRAM_H

#include <map>
#include <string>
using namespace std;

class FVBigram {
private:
	string originWord;
	string linkedWord;
	int bondCount;
	map<string, int> punctuationBonds;

public:
	FVBigram(string originWord, string linkedWord, const string& punctuation = "");
	const string& GetOriginWord() const;
	const string& GetLinkedWord() const;
	int GetBondCount() const;
	const map<string, int>& GetPunctuationBonds() const;
	void StrengthenBond(const string& punctuation = "");
};

#endif
