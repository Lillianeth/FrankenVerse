#include "FVGenerator.h"
#include <cmath>
#include <cstdlib>

//CITACION
//long long allows us to store larger integer values than int on our compiler
//reference: https://cplusplus.com/doc/tutorial/variables/
//long long helps prevent overflow when multiplying large numbers
//reference: https://cplusplus.com/doc/tutorial/variables/

//this constructor connects the generator to our trained model and corpus
FVGenerator::FVGenerator(const FVModel& model, const FVCorpus& corpus) : model(model), corpus(corpus) {
}

//--------------------------------------------------------------------------------------------------
//this function generates a random ticket based on the total weight
long long FVGenerator::DrawTicket(long long totalWeight) const {
	if (totalWeight <= 0) {
		return 0;
	}
	return 1 + rand() % totalWeight;
}

//--------------------------------------------------------------------------------------------------
//this function predicts the next word using its learned frequency
const FVBigram* FVGenerator::PredictNextWord(const string& currentWord, double temperature) const {

	//gets the possible connections of the current word
	const vector<FVBigram>* wordBonds = model.GetWordBonds(currentWord);

	if (wordBonds == nullptr || wordBonds->empty()) {
		return nullptr;
	}
	//uses a different prediction when the temperature is not 1
	if (temperature != 1.0) {
		return PredictTemperedWord(*wordBonds, temperature);
	}
	long long totalWeight = 0;

	//this loop adds the frequency of every possible next word
	for (size_t bondIndex = 0; bondIndex < wordBonds->size(); bondIndex++) {
		const FVBigram& bond = (*wordBonds)[bondIndex];
		totalWeight += bond.GetBondCount();
	}
	//words with higher frequencies get more chances to be selected
	long long randomWeight = DrawTicket(totalWeight);
	long long cumulativeWeight = 0;

	//this loop finds the bigram that matches our random ticket
	for (size_t bondIndex = 0; bondIndex < wordBonds->size(); bondIndex++) {
		const FVBigram& bond = (*wordBonds)[bondIndex];

		cumulativeWeight += bond.GetBondCount();
		if (randomWeight <= cumulativeWeight) {
			//returns the memory address of the selected bigram
			return &bond;
		}
	}
	return nullptr;
}

//--------------------------------------------------------------------------------------------------
//this function predicts the next word using temperature
const FVBigram* FVGenerator::PredictTemperedWord(
	const vector<FVBigram>& wordBonds, double temperature) const {

	double exponent = 1.0 / temperature;
	double totalWeight = 0.0;

	//this loop calculates the new weights based on temperature
	//pow() raises a number to a given power
	//reference: https://cplusplus.com/reference/cmath/pow/
	for (size_t bondIndex = 0; bondIndex < wordBonds.size(); bondIndex++) {
		int bondCount = wordBonds[bondIndex].GetBondCount();
		double adjustedWeight = pow(bondCount, exponent);
		totalWeight += adjustedWeight;
	}
	//converts a random integer into a decimal between 0 and 1, excluding 1
	//RAND_MAX is the largest value that rand() can return
	//reference: https://cplusplus.com/reference/cstdlib/RAND_MAX/
	double randomNumber = rand() / (RAND_MAX + 1.0);
	double randomWeight = randomNumber * totalWeight;

	double cumulativeWeight = 0.0;

	//this loop finds the bigram that matches our random weight
	for (size_t bondIndex = 0; bondIndex < wordBonds.size(); bondIndex++) {
		int bondCount = wordBonds[bondIndex].GetBondCount();
		double adjustedWeight = pow(bondCount, exponent);

		cumulativeWeight += adjustedWeight;
		if (randomWeight < cumulativeWeight) {
			return &wordBonds[bondIndex];
		}
	}
	//returns the last bigram if rounding affects the selection
	return &wordBonds.back();
}

//--------------------------------------------------------------------------------------------------
//this function checks if the temperature is between 0.25 and 4.0
bool FVGenerator::IsValidTemperature(double temperature) {
	return temperature >= 0.25 && temperature <= 4.0;
}

//--------------------------------------------------------------------------------------------------
//this function predicts the punctuation between two connected words
string FVGenerator::PredictPunctuation(const FVBigram& bond) const {
    const map<string, int>& punctuationBonds = bond.GetPunctuationBonds();

    long long randomWeight = DrawTicket(bond.GetBondCount());
    long long cumulativeWeight = 0;

    //this loop adds the frequency of each punctuation mark
    for (map<string, int>::const_iterator mark = punctuationBonds.begin();
        mark != punctuationBonds.end(); mark++) {
        cumulativeWeight += mark->second;

        if (randomWeight <= cumulativeWeight) {
            return mark->first;
        }
    }
    //returns no punctuation if no mark was selected
    return "";
}

//--------------------------------------------------------------------------------------------------
//this function selects a starting word when no connection is found
string FVGenerator::RestartVerse() const {
	const vector<string>& poemStarts = corpus.GetPoemStarts();

	//prevents us from selecting a word from an empty vector
	if (poemStarts.empty()) {
		return "";
	}
	/* [0]the [1]night [2]once [3]love [4]i	23 mod 5=3, return love */
	//selects a random position from our vector
	size_t startIndex = rand() % poemStarts.size();

	return poemStarts[startIndex];
}

//--------------------------------------------------------------------------------------------------
//this function checks if the original prompt ends with a letter
bool FVGenerator::PromptEndsWithLetter(const string& seedPhrase) const {
	if (seedPhrase.empty()) {
		return false;
	}
	char lastLetter = seedPhrase.back();
	//checks if the last character is a normal english letter
	if ((lastLetter >= 'a' && lastLetter <= 'z') || (lastLetter >= 'A' && lastLetter <= 'Z')) {
		return true;
	}
	//checks for supported accented letters that use two bytes
	if (seedPhrase.size() >= 2) {
		string lastCharacter = seedPhrase.substr(seedPhrase.size() - 2);
		vector<string> words = FVCorpus::NormalizeWords(lastCharacter);

		if (!words.empty() && words[0] == lastCharacter) {
			return true;
		}
	}
	return false;
}

//--------------------------------------------------------------------------------------------------
//this function adds the predicted word and punctuation to our poem
void FVGenerator::AppendWord(string& verse, const string& word, const string& punctuation, bool restarting) const {

	//starts a new line when the generator cannot find a connection
	if (restarting) {
		if (!verse.empty() && verse.back() != '\n') {
			verse += '\n';
		}
	}
	else {
		size_t markIndex = 0;
		//this loop adds the punctuation before the next word
		while (markIndex < punctuation.size()) {
			//special dashes need a space before them
			if (punctuation.substr(markIndex, 3) == "—" || punctuation.substr(markIndex, 3) == "–") {
				verse += ' ';
				verse += punctuation.substr(markIndex, 3);
				markIndex += 3;
			}
			else {
				verse += punctuation[markIndex];
				markIndex++;
			}
		}
		//adds a space only if the verse does not already end with whitespace
		if (!verse.empty()) {
			char lastLetter = verse.back();

			if (lastLetter != ' ' && lastLetter != '\n' && lastLetter != '\t' && lastLetter != '\r' && lastLetter != '\v' && lastLetter != '\f') {
				verse += ' ';
			}
		}
	}

	verse += word;
}

//this function returns '.', '!' or '?' if found in the punctuation string
char GetSentenceEndMark(const string& punctuation) {
	for (size_t i = 0; i < punctuation.size(); i++) {
		if (punctuation[i] == '.' || punctuation[i] == '!' || punctuation[i] == '?') {
			return punctuation[i];
		}
	}
	return '\0';
}

//--------------------------------------------------------------------------------------------------
/*
							predictWord
								  |
							bond == nullptr?
					  yes				   no
					   |				    |
					restartVerse		predictPunctuation
					  | 				    |
					  |						|
					appendWord			appendWord
					  |						|
					  ____generateWord++_____

*/
//this function generates 50 additional words from the users prompt
bool FVGenerator::StitchVerse(const string& seedPhrase, string& stitchedVerse, double temperature) const {
	if (!IsValidTemperature(temperature)) {
		stitchedVerse = seedPhrase;
		return false;
	}
	vector<string> seedWords = FVCorpus::NormalizeWords(seedPhrase);
	string currentWord;

	//prediction starts from the last word of the prompt
	if (!seedWords.empty()) {
		currentWord = seedWords.back();
	}
	//stores the poem temporarily until all 50 words are generated
	string verse = seedPhrase;

	//this loop predicts one word at a time
	for (int generatedWords = 0; generatedWords < 64; generatedWords++) {
		const FVBigram* bond = PredictNextWord(currentWord, temperature);

		//starts again from a corpus word if no connection is found
		if (bond == nullptr) {
			//stop here if we already generated at least 50 words
			if (generatedWords >= 50) {
				break;
			}
			currentWord = RestartVerse();

			if (currentWord.empty()) {
				stitchedVerse = seedPhrase;
				return false;
			}
			AppendWord(verse, currentWord, "", true);
		}
		else {
			string punctuation = PredictPunctuation(*bond);

			//preserves the punctuation and spaces already typed by the user
			if (generatedWords == 0 && !PromptEndsWithLetter(seedPhrase)) {
				punctuation.clear();
			}
			//if we reached 50 words and the next mark ends a sentence, finish the poem
			if (generatedWords >= 50) {
				char endMark = GetSentenceEndMark(punctuation);
				if (endMark != '\0') {
					verse += endMark;
					break;
				}
			}
			//the predicted word becomes the current word for the next iteration
			currentWord = bond->GetLinkedWord();
			AppendWord(verse, currentWord, punctuation, false);
		}
	}

	//add a period if the loop reached 65 words without finding sentence punctuation
	if (!verse.empty() && verse.back() != '.' && verse.back() != '!' && verse.back() != '?') {
		verse += '.';
	}

	stitchedVerse = verse;
	return true;
}
//--------------------------------------------------------------------------------------------------