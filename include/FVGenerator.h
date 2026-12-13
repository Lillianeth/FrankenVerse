#ifndef FVGENERATOR_H
#define FVGENERATOR_H

#include <string>
#include "FVCorpus.h"
#include "FVModel.h"
using namespace std;

class FVGenerator {
private:
	const FVModel& model;
	const FVCorpus& corpus;

	long long DrawTicket(long long totalWeight) const;
	const FVBigram* PredictNextWord(const string& currentWord, double temperature) const;
	const FVBigram* PredictTemperedWord(const vector<FVBigram>& wordBonds, double temperature) const;
	string PredictPunctuation(const FVBigram& bond) const;
	string RestartVerse() const;
	bool PromptEndsWithLetter(const string& seedPhrase) const;
	void AppendWord(string& verse, const string& word, const string& punctuation, bool restarting) const;

public:
	FVGenerator(const FVModel& model, const FVCorpus& corpus);
	static bool IsValidTemperature(double temperature);
	bool StitchVerse(const string& seedPhrase, string& stitchedVerse, double temperature = 1.0) const;
};

#endif
