#include "FVCorpus.h"
#include <fstream>
#include <iostream>

//this function checks if the current position contains a supported letter
size_t FVCorpus::GetLetterLength(const string& verseText, size_t position) {

	if (position >= verseText.size()) {
		return 0;
	}
	char letter = verseText[position];

	//checks normal english letters
	if ((letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z')) {
		return 1;
	}
	//special letters that can appear in our poems
	string specialLetters[] = { "è", "ê", "æ", "é", "à", "á", "ë" };

	//this loop searches for a supported special letter
	for (int i = 0; i < 7; i++) {
		if (verseText.compare(position, 2, specialLetters[i]) == 0) {
			return 2;
		}
	}
	return 0;
}

//-------------------------------------------------------------------------------------------------------------
//this function reads one word at a time and saves the punctuation before it
bool FVCorpus::ReadNextWord(const string& verseText, size_t& position, string& word, string& punctuation) {

	word.clear();

	const string punctuationMarks = ".,;:!?";

	//this loop skips spaces and collects punctuation before the next word
	while (position < verseText.size() && GetLetterLength(verseText, position) == 0) {
		//checks for special dashes that use three bytes
		if (verseText.substr(position, 3) == "—" || verseText.substr(position, 3) == "–") {
			punctuation += verseText.substr(position, 3);
			position += 3;
		}
		else {
			//linear search to check if the character is a punctuation mark
			for (size_t i = 0; i < punctuationMarks.size(); i++) {
				if (verseText[position] == punctuationMarks[i]) {
					punctuation += verseText[position];
					break;
				}
			}
			position++;
		}
	}
	size_t letterLength = GetLetterLength(verseText, position);

	//this loop builds the word one letter at a time
	while (letterLength != 0) {
		char letter = verseText[position];
		//converts capital letters to lowercase using ASCII
		if (letter >= 'A' && letter <= 'Z') {
			word += static_cast<char>(letter - 'A' + 'a');
		}
		else {
			//copies all the bytes of the current letter
			for (size_t i = 0; i < letterLength; i++) {
				word += verseText[position + i];
			}
		}
		position += letterLength;
		size_t joinerLength = 0;
		char joiner = '\'';
		//checks for apostrophes and hyphens inside a word
		if (position < verseText.size() && (verseText[position] == '\'' || verseText[position] == '-')) {
			joiner = verseText[position];
			joinerLength = 1;
		}
		else if (verseText.substr(position, 3) == "’") {
			joinerLength = 3;
		}
		//keeps the apostrophe or hyphen only if another letter follows it
		if (joinerLength != 0 && GetLetterLength(verseText, position + joinerLength) != 0) {
			word += joiner;
			position += joinerLength;
		}
		letterLength = GetLetterLength(verseText, position);
	}
	return !word.empty();
}

//-------------------------------------------------------------------------------------------------------------
//this function separates a text into individual words
vector<string> FVCorpus::NormalizeWords(const string& verseText) {
	vector<string> words;
	size_t position = 0;
	string word;
	string punctuation;
	//this loop reads one word at a time and adds it to our vector
	while (ReadNextWord(verseText, position, word, punctuation)) {
		words.push_back(word);
		//punctuation is not needed for this function
		punctuation.clear();
	}
	return words;
}

//-------------------------------------------------------------------------------------------------------------
//this function reads our poems and trains the model using pairs of words
bool FVCorpus::ReadPoems(istream& input, const string& author, FVModel& model) {
	vector<string> verseLines;
	string verseLine;

	//this loop reads all the lines before training the model
	while (getline(input, verseLine)) {
		//removes the invisible utf-8 mark at the beginning of some files
		if (verseLines.empty() && verseLine.compare(0, 3, "\xEF\xBB\xBF") == 0) {
			verseLine.erase(0, 3);
		}
		verseLines.push_back(verseLine);
	}

	//CITATION
	//checks if the file was read completely without a serious reading error
	//bad() checks for a serious error and eof() checks for the end of the file
	//references:
	//https://cplusplus.com/reference/ios/ios/bad/
	//https://cplusplus.com/reference/ios/ios/eof/

	//prevents training if something went wrong while reading the file
	if (input.bad() || !input.eof()) {
		return false;
	}
	bool insidePoem = false;
	string originWord;
	string linkedWord;
	string punctuation;

	//this loop goes through every line of the poetry file
	for (size_t lineIndex = 0; lineIndex < verseLines.size(); lineIndex++) {
		const string& line = verseLines[lineIndex];
		size_t firstText = 0;
		//this loop skips any spaces before the text
		while (firstText < line.size() && (line[firstText] == ' ' || line[firstText] == '\t' || line[firstText] == '\r')) {
			firstText++;
		}
		//a new title means we are starting a different poem
		if (line.substr(firstText, 7) == "[TITLE]") {
			insidePoem = true;
			originWord.clear();
			punctuation.clear();
			continue;
		}
		if (!insidePoem) {
			continue;
		}
		size_t position = 0;

		//this loop reads each word and connects it to the previous word
		while (ReadNextWord(line, position, linkedWord, punctuation)) {
			if (originWord.empty()) {
				poemStarts.push_back(linkedWord);
			}
			else {
				model.RegisterBond(originWord, linkedWord, punctuation);
			}
			wordCounts[linkedWord]++;
			authorWordCounts[author]++;
			//the current word becomes the origin of the next bigram
			originWord = linkedWord;
			punctuation.clear();
		}
	}
	return true;
}

//-------------------------------------------------------------------------------------------------------------
//this function opens our poetry files and trains the model
bool FVCorpus::Train(const string& corpusPath, FVModel& model) {
	const int totalFiles = 5;

	//both arrays use the same positions for the files and their authors
	const string poemFiles[totalFiles] = {
		"blake.txt", "frost.txt", "lovecraft.txt", "millay.txt", "poe.txt"
	};
	const string authors[totalFiles] = {
		"William Blake", "Robert Frost", "H. P. Lovecraft", "Edna St. Vincent Millay", "Edgar Allan Poe"
	};
	//temporary objects protect our old training data if something goes wrong
	FVCorpus trainedCorpus;
	FVModel trainedModel;

	//this loop opens and reads each poetry file
	for (int fileIndex = 0; fileIndex < totalFiles; fileIndex++) {
		string filePath = corpusPath + "/" + poemFiles[fileIndex];
		ifstream input(filePath);

		if (!input || !trainedCorpus.ReadPoems(input, authors[fileIndex], trainedModel)) {
			cerr << "Could not read corpus file: " << filePath << '\n';
			return false;
		}
	}
	//replaces the old training data after all files are read successfully
	*this = trainedCorpus;
	model = trainedModel;

	return true;
}

//-------------------------------------------------------------------------------------------------------------
//returns each word and how many times it appears in our poems
const map<string, int>& FVCorpus::GetWordCounts() const {
	return wordCounts;
}

//-------------------------------------------------------------------------------------------------------------
//returns the total number of words read from each author
const map<string, int>& FVCorpus::GetAuthorWordCounts() const {
	return authorWordCounts;
}

//-------------------------------------------------------------------------------------------------------------
//returns the first word of each nonempty poem
//these words help the generator start again when no connection is found
const vector<string>& FVCorpus::GetPoemStarts() const {
	return poemStarts;
}
//-------------------------------------------------------------------------------------------------------------