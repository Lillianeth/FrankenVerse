#include "FVBigram.h"

//here we create a connection between two words for the first time
FVBigram::FVBigram(string originWord, string linkedWord, const string& punctuation) {
	this->originWord = originWord;
	this->linkedWord = linkedWord;

	//we start at 1 because we just found this connection
	this->bondCount = 1;

	//an empty string means there is no punctuation between the words
	this->punctuationBonds[punctuation] = 1;
}

//returns the first word of our bigram
const string& FVBigram::GetOriginWord() const {
	return originWord;
}

//returns the word that comes after the origin word
const string& FVBigram::GetLinkedWord() const {
	return linkedWord;
}

//returns how many times we found this connection in our poems
int FVBigram::GetBondCount() const {
	return bondCount;
}

//returns the punctuation marks we found and how many times they appeared
const map<string, int>& FVBigram::GetPunctuationBonds() const {
	return punctuationBonds;
}

//we call this function when we find the same pair of words again
void FVBigram::StrengthenBond(const string& punctuation) {
	//we increase the count of the punctuation we found
	punctuationBonds[punctuation]++;

	//we also increase the total count of this connection
	bondCount++;
}