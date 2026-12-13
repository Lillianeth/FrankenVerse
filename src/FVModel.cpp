#include "FVModel.h"

//this function uses linear search to find an existing connection
int FVModel::FindBond(const vector<FVBigram>& wordBonds, const string& linkedWord) const {

	//this loop compares each connected word with the word we are looking for
	for (int bondIndex = 0; bondIndex < static_cast<int>(wordBonds.size()); bondIndex++) {
		if (wordBonds[bondIndex].GetLinkedWord() == linkedWord) {
			return bondIndex;
		}
	}
	//returns -1 if the connection does not exist
	return -1;
}

//-----------------------------------------------------------------------------------------------------
//this function creates a new connection or increases the count of an existing one
void FVModel::RegisterBond(const string& originWord, const string& linkedWord, const string& punctuation) {

	//CITATION
	//source: https://catsai.agency/en/learn/llm/4

	//gets the vector connected to the origin word
	vector<FVBigram>& wordBonds = verseNetwork[originWord];

	int bondIndex = FindBond(wordBonds, linkedWord);

	//creates a new bigram if the connection does not exist
	if (bondIndex == -1) {
		wordBonds.push_back(FVBigram(originWord, linkedWord, punctuation));
	}
	else {
		//increases the count if the connection already exists
		wordBonds[bondIndex].StrengthenBond(punctuation);
	}
}

//-----------------------------------------------------------------------------------------------------
//this function returns the possible next words connected to the origin word
const vector<FVBigram>* FVModel::GetWordBonds(const string& originWord) const {

	//checks if the word exists in our map
	if (verseNetwork.count(originWord) == 0) {
		return nullptr;
	}
	//returns the memory address of the vector connected to the word
	return &verseNetwork.at(originWord);
}
//-----------------------------------------------------------------------------------------------------