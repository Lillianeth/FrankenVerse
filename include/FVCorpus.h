#ifndef FVCORPUS_H
#define FVCORPUS_H

#include <istream>
#include <map>
#include <string>
#include <vector>
#include "FVModel.h"
using namespace std;

class FVCorpus {
private:
	map<string, int> wordCounts;
	map<string, int> authorWordCounts;
	vector<string> poemStarts;

	static size_t GetLetterLength(const string& verseText, size_t position);
	static bool ReadNextWord(const string& verseText, size_t& position, string& word, string& punctuation);

public:
	bool Train(const string& corpusPath, FVModel& model);
	bool ReadPoems(istream& input, const string& author, FVModel& model);
	static vector<string> NormalizeWords(const string& verseText);

	const map<string, int>& GetWordCounts() const;
	const map<string, int>& GetAuthorWordCounts() const;
	const vector<string>& GetPoemStarts() const;
};

#endif
