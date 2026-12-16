#include "FVConsole.h"
#include <fstream>
#include <sstream>
#include "FVGenerator.h"
#include <chrono>
#include <thread>


/* -----
 Gemini prompt citation:
'what c++ library allows me to simulate loading screens and clearing output without depending on system() or Sleep()? (which only work for windows)'
the generated text helped me find the tools I needed to code the function PauseMs() and ClearScreen()
(reference: https://cplusplus.com/reference/thread/this_thread/sleep_for/
https://cplusplus.com/reference/chrono/milliseconds/
https://en.wikipedia.org/wiki/ANSI_escape_code#CSI_(Control_Sequence_Introducer)_sequences).
accessed: Dec. 2026
-------- */

//this function clears the terminal screen and scrollback using ANSI escape codes
void ClearScreen(ostream& output) {
	output << "\033[2J\033[3J\033[H";
	output.flush();
}

//pauses the program for some milliseconds
void PauseMs(int milliseconds) {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

//prints a small animation (shows a loading bar before showing the generated poem)
void ShowStitchingAnimation(ostream& output) {
	ClearScreen(output);
    const string frames[] = {
        "Stitching verses [##--------] 20%",
        "Stitching verses [#####-----] 50%",
        "Stitching verses [########--] 80%",
        "Stitching verses [##########] 100%"
    };
    for (int i = 0; i < 4; i++) {
        output << '\r' << frames[i] << flush;
        PauseMs(200);
    }
    ClearScreen(output);
}

void WaitForEnter(istream& input, ostream& output) {
	output << "\nPress Enter to continue...";
	string dummy;
	getline(input, dummy);
}

//this function checks if a character is a space or another whitespace character
bool IsWhitespace(char letter) {
	return letter == ' ' || letter == '\n' || letter == '\t' || letter == '\r' || letter == '\v' || letter == '\f';
}

/*
*i can use the standard fucntion from cctype library but imma think later
bool EndsSentence(const string& text){
	size_t position=text.size();
	while(position> 0){
		char letter = text[position-1];
		if(!isspace(static_cast<unsigned char>(letter) && letter != '"'.....){
			return letter == '.' || .....;
	}
	position --;
}
return false;
*/

//----------------------------------------------------------------------------------------------------------
//here check if our text ends with a sentence mark
bool EndsSentence(const string& text) {
	int position = static_cast<int>(text.size());
	while (position > 0) {
		char letter = text[position - 1];
		//we skip spaces, quotes and closing brackets
		if (!IsWhitespace(letter) && letter != '"' && letter != '\'' && letter != ')' && letter != ']') {
			return letter == '.' || letter == '!' || letter == '?';
		}
		position--;
	}
	return false;
}

//----------------------------------------------------------------------------------------------------------
////here this function capitalize the first letter of a generated word
void CapitalizeGeneratedWord(string& piece, const string& word, bool capitalizeNext) {
	bool isPronoun = false;
	//bool isPronoun = word == "i" || word == "i'm" || word == "i'd" || word == "i'll" || word == "i've";
	//check if the word is i or one of its contractions
	if (word == "i" || word == "i'm" || word == "i'd" || word == "i'll" || word == "i've") {
		isPronoun = true;
	}
	//make sure we have something to capitalize
	if (piece.empty()) {
		return;
	}
	//capitalize the word if it is i or starts a new sentence
	if (isPronoun || capitalizeNext) {

		//checks if the first letter is lowercase
		if (piece[0] >= 'a' && piece[0] <= 'z') {
			//example: night
			//n i g h t
			//0 1 2 3 4

			//converts n into N using ASCII values
			//110 - 97 + 65 = 78
			piece[0] = static_cast<char>(piece[0] - 'a' + 'A');
		}
	}
}

//----------------------------------------------------------------------------------------------------------
//this function gives our generated poem its final format
string FormatPoem(const string& seedPhrase, const string& stitchedVerse, int wordsPerLine) {
	//keep the original phrase without changing it
	string poem = seedPhrase;
	//start reading after the original phrase
	size_t position = seedPhrase.size();

	int wordsOnLine = 0;
	int lineCount = 0;
	bool pendingSpace = false;
	bool capitalizeNext = seedPhrase.empty() || EndsSentence(seedPhrase);

	//this loop reads the generated part of our poem
	while (position < stitchedVerse.size()) {
		char letter = stitchedVerse[position];
		//start a new line if the generator added a line break
		if (letter == '\n') {
			poem += '\n';
			wordsOnLine = 0;
			lineCount++;
			if (lineCount % 4 == 0) {
				poem += '\n';
			}
			pendingSpace = false;
			capitalizeNext = true;
			position++;
		}
		//remember if there is a space before the next word
		else if (IsWhitespace(letter)) {
			pendingSpace = true;
			position++;
		}
		else {
			/*
			n i g h t , . f a l l  s
			0 1 2 3 4 5 6 7 8 9 10 11
			while condition: falsepiece = "night,"
			start = 0;
			position = 6;
			string piece = stitchedVerse.substr(0, 6);
			*/

			size_t start = position;
			//this loop reads until it finds a whitespace character
			while (position < stitchedVerse.size() && !IsWhitespace(stitchedVerse[position])) {
				position++;
			}
			//extract the part of the poem that we just read
			string piece = stitchedVerse.substr(start, position - start);

			//check if this piece contains a word
			vector<string> words = FVCorpus::NormalizeWords(piece);

			//start a new line when we reach our word limit
			if (!words.empty() && wordsOnLine == wordsPerLine && pendingSpace) {
				poem += '\n';
				wordsOnLine = 0;
				lineCount++;
				if (lineCount % 4 == 0) {
					poem += '\n';
				}
			}
			else if (pendingSpace) {
				poem += ' ';
			}

			//capitalize the word if needed and increase our word count
			if (!words.empty()) {
				CapitalizeGeneratedWord(piece, words[0], capitalizeNext);
				wordsOnLine++;
				capitalizeNext = false;
			}

			//check if the next word should start with a capital letter
			if (EndsSentence(piece)) {
				capitalizeNext = true;
			}
			//add the formatted piece to our poem
			poem += piece;
			pendingSpace = false;
		}
	}
	return poem;
}

//----------------------------------------------------------------------------------------------------------
int ReadChoice(istream& input, ostream& output, int lastChoice) {
	string line;
	while (getline(input, line)) {
		//reads the information stored in our string
		istringstream choiceInput(line);
		int choice = 0;
		char extra;
		//checks if we can read an integer, if there are no extra characters, and if it's within the options
		if (choiceInput >> choice && !(choiceInput >> extra) && choice >= 1 && choice <= lastChoice) {
			return choice;
		}
		//asks the user to try again
		output << "Invalid choice. Enter a number from 1 to " << lastChoice << ": ";
	}
	//returns 0 when there is no more input
	return 0;
}

//----------------------------------------------------------------------------------------------------------
//this function returns the last word of the users phrase
string LastPromptWord(const string& seedPhrase) {
	//separates the phrase into individual words
	vector<string> words = FVCorpus::NormalizeWords(seedPhrase);
	if (words.empty()) {
		return "";
	}
	//returns the last word from our vector
	return words.back();
}

//----------------------------------------------------------------------------------------------------------
//this function reads the users prompt and checks if we can generate from it
bool ReadSeedPhrase(istream& input, ostream& output, const FVModel& model, string& seedPhrase) {
	while (true) {
		output << "Enter a word or phrase: ";

		//returns false if there is no more input
		if (!getline(input, seedPhrase)) {
			return false;
		}
		string seedWord = LastPromptWord(seedPhrase);
		if (seedWord.empty()) {
			output << "Enter a prompt with at least one word.\n";
			continue;
		}
		//gets the possible next words connected to the last word of the prompt
		const vector<FVBigram>* wordBonds = model.GetWordBonds(seedWord);
		//the prompt is valid if the pointer exists and has word connections
		if (wordBonds != nullptr && !wordBonds->empty()) {
			return true;
		}
		//gives the user three options when no connections are found
		output << "No successors for \"" << seedWord << "\".\n"
			<< "1. Enter another prompt\n"
			<< "2. Let FrankenVerse choose a starting word\n"
			<< "3. Keep the prompt and restart on a new line\n"
			<< "Choice: ";

		int choice = ReadChoice(input, output, 3);
		if (choice == 0) {
			return false;
		}
		if (choice == 2) {
			//an empty prompt tells the generator to start with a corpus word
			seedPhrase.clear();
			return true;
		}
		if (choice == 3) {
			//keeps the original prompt and lets the generator restart
			return true;
		}
		//option 1 repeats the loop and asks for another prompt
	}
}

//----------------------------------------------------------------------------------------------------------
//this function reads and validates the temperature entered by the user
//we use a range from 0.25 to 4 to control how predictable our poems are
//a temperature of 1 keeps the original frequencies learned from the corpus
bool ReadTemperature(istream& input, ostream& output, double& temperature) {
	output << "Temperature (0.25 to 4, default 1): ";
	string line;
	while (getline(input, line)) {
		istringstream temperatureInput(line);

		double nextTemperature = 0;
		char extra;

		//checks if the input is a number without extra characters
		//also checks if the temperature is within the allowed range
		if (temperatureInput >> nextTemperature && !(temperatureInput >> extra) && FVGenerator::IsValidTemperature(nextTemperature)) {
			temperature = nextTemperature;
			return true;
		}
		output << "Invalid temperature. Enter a number from 0.25 to 4: ";
	}
	return false;
}

//----------------------------------------------------------------------------------------------------------
//this function displays the information collected during training
void ShowTrainingStats(ostream& output, const FVCorpus& corpus, const FVModel& model) {

	const map<string, int>& wordCounts = corpus.GetWordCounts();
	const map<string, int>& authorCounts = corpus.GetAuthorWordCounts();

	int wordsProcessed = 0;
	int bigramObservations = 0;
	size_t uniqueBigrams = 0;

	//CITATION
	//chatgpt assistance, OpenAI (2026)
	//prompt: how can i go through a map and display each authors name and the number of words using a traditional for loop?
	//chatgpt explained how to go through a map using const_iterator, access its keys and values, and use a nested loop to count bigrams.
	//source: https://chatgpt.com/
	//also -> https://stackoverflow.com/questions/26281979/how-do-you-loop-through-a-stdmap

	//this loop goes through every word stored in our map
	for (map<string, int>::const_iterator word = wordCounts.begin();
		word != wordCounts.end(); word++) {
		wordsProcessed += word->second;

		//gets the connections of the current word
		const vector<FVBigram>* wordBonds = model.GetWordBonds(word->first);
		if (wordBonds != nullptr) {
			uniqueBigrams += wordBonds->size();
			//this loop adds the frequency of each bigram
			for (size_t bondIndex = 0; bondIndex < wordBonds->size(); bondIndex++) {
				const FVBigram& bond = (*wordBonds)[bondIndex];
				bigramObservations += bond.GetBondCount();
			}
		}
	}
	output << "\nTraining statistics\n";
	output << "Words processed: " << wordsProcessed << '\n';
	output << "Unique words: " << wordCounts.size() << '\n';
	output << "Bigram observations: " << bigramObservations << '\n';
	output << "Unique bigrams: " << uniqueBigrams << '\n';
	output << "Nonempty poems: " << corpus.GetPoemStarts().size() << '\n';

	//this loop displays the number of words learned from each author
	for (map<string, int>::const_iterator author = authorCounts.begin();
		author != authorCounts.end(); author++) {

		output << "  " << author->first << ": " << author->second << " words\n";
	}
}

//----------------------------------------------------------------------------------------------------------
//this function shows the possible next words and their frequencies
bool ExploreWord(istream& input, ostream& output, const FVModel& model) {
	output << "Enter a word to explore: ";
	string line;

	if (!getline(input, line)) {
		return false;
	}
	string word = LastPromptWord(line);

	if (word.empty()) {
		output << "Enter at least one word to see its connections.\n";
		return true;
	}
	//this pointer gives us access to the vector of connected words
	const vector<FVBigram>* wordBonds = model.GetWordBonds(word);

	if (wordBonds == nullptr || wordBonds->empty()) {
		output << "No successors for \"" << word << "\".\n";
		return true;
	}

	//make a copy of the vector so we can sort it without changing the model
	vector<FVBigram> sortedBonds = *wordBonds;

	//selection sort from highest frequency to lowest
	for (size_t i = 0; i < sortedBonds.size(); i++) {
		size_t maxIndex = i;
		for (size_t j = i + 1; j < sortedBonds.size(); j++) {
			if (sortedBonds[j].GetBondCount() > sortedBonds[maxIndex].GetBondCount()) {
				maxIndex = j;
			}
		}
		if (maxIndex != i) {
			FVBigram temp = sortedBonds[i];
			sortedBonds[i] = sortedBonds[maxIndex];
			sortedBonds[maxIndex] = temp;
		}
	}

	output << "Successors of \"" << word << "\":\n";

	//this loop goes through all the sorted connections of the selected word
	for (size_t bondIndex = 0; bondIndex < sortedBonds.size(); bondIndex++) {
		const FVBigram& bond = sortedBonds[bondIndex];
		output << "  " << bond.GetLinkedWord() << ": " << bond.GetBondCount() << '\n';
	}
	return true;
}

//----------------------------------------------------------------------------------------------------------
//this function checks if the poem can be saved with the given name
bool IsPoemFileName(const string& name) {
	if (name.empty()) {
		return false;
	}
	string upperName;
	//this loop checks the allowed characters and converts letters to uppercase
	for (size_t position = 0; position < name.size(); position++) {
		char letter = name[position];
		if (letter >= 'a' && letter <= 'z') {
			upperName += static_cast<char>(letter - 'a' + 'A');
		}
		else if ((letter >= 'A' && letter <= 'Z') || (letter >= '0' && letter <= '9') || letter == '_' || letter == '-') {
			upperName += letter;
		}
		else {
			return false;
		}
	}
	//these names are reserved by windows
	if (upperName == "CON" || upperName == "PRN" || upperName == "AUX" || upperName == "NUL") {
		return false;
	}
	//prevents names like COM1 or LPT1 from being used
	if (upperName.size() == 4 && upperName[3] >= '0' && upperName[3] <= '9' && (upperName.substr(0, 3) == "COM" || upperName.substr(0, 3) == "LPT")) {
		return false;
	}
	return true;
}

//----------------------------------------------------------------------------------------------------------
//this function saves the generated poem into a txt file
bool ExportPoem(istream& input, ostream& output, const string& outputFolder, const string& poem) {
	output << "File name (letters, numbers, hyphens or underscores): ";
	string name;

	if (!getline(input, name)) {
		return false;
	}
	//removes the extension if the user already included .txt
	if (name.size() >= 4 && name.compare(name.size() - 4, 4, ".txt") == 0) {
		name.erase(name.size() - 4);
	}
	if (!IsPoemFileName(name)) {
		output << "Invalid file name. Use a plain name such as night-verse.txt.\n";
		return true;
	}
	string filePath = outputFolder + "/" + name + ".txt";

	//checks if the file already exists so we don't replace another poem
	ifstream existing(filePath);
	if (existing) {
		output << "That file already exists. Choose another name.\n";
		return true;
	}
	//CITATION
	//binary mode saves the poem without changing its original line breaks
	//reference: https://cplusplus.com/reference/fstream/ofstream/ofstream/
	//https://cplusplus.com/reference/ios/ios_base/openmode/
	ofstream poemFile(filePath, ios::binary);

	if (!poemFile) {
		output << "Could not open the poem file.\n";
		return true;
	}
	poemFile << poem << '\n';
	poemFile.close();
	//checks if the file was written and closed successfully
	if (!poemFile) {
		output << "Could not finish writing the poem file.\n";
		return true;
	}
	output << "Saved to " << filePath << '\n';
	return true;
}

//----------------------------------------------------------------------------------------------------------
//this function controls the main menu and the interaction with the user
int RunConsole(istream& input, ostream& output, const FVCorpus& corpus, const FVModel& model, const string& outputFolder) {
	// ShowTrainingStats(output, corpus, model);
	//prevents the program from generating poems without training data
	if (corpus.GetPoemStarts().empty()) {
		output << "The training files contain no usable poems.\n";
		return 1;
	}
	const FVGenerator generator(model, corpus);
	double temperature = 1.0;
	//stores the latest poem in case the user wants to save it
	string lastPoem;

	//this loop keeps the menu running until the user decides to exit
	while (true) {
		output << "FrankenVerse\n"
			<< "\n [1] Stitch a new poem\n"
			<< " [2] Save last poem to file\n"
			<< " [3] Adjust temperature (current: " << temperature << ")\n"
			<< " [4] Explore word connections\n"
			<< " [5] View training statistics\n"
			<< " [6] Exit laboratory\n\n"
			<< " Choice: ";
		int choice = ReadChoice(input, output, 6);
		if (choice == 0 || choice == 6) {
			ClearScreen(output);
			output << "Goodbye forever.\n";
			return 0;
		}
		//option 1 generates and formats a new poem
		if (choice == 1) {
			string seedPhrase;
			string stitchedVerse;
			ClearScreen(output);
			if (!ReadSeedPhrase(input, output, model, seedPhrase)) {
				return 0;
			}
			if (generator.StitchVerse(seedPhrase, stitchedVerse, temperature)) {
				output << '\n';
				ShowStitchingAnimation(output);
				//formats the poem with 8 generated words per line
				lastPoem = FormatPoem(seedPhrase, stitchedVerse, 8);
				output << "\n--- Poem ---\n" << lastPoem << "\n--- End poem ---\n";
			}
			else {
				ClearScreen(output);
				output << "FrankenVerse could not finish a poem.\n";
			}
			WaitForEnter(input, output);
			ClearScreen(output);
		}
		//option 2 saves the last generated poem
		else if (choice == 2) {
			ClearScreen(output);
			if (lastPoem.empty()) {
				output << "Generate a poem before saving.\n";
			}
			else if (!ExportPoem(input, output, outputFolder, lastPoem)) {
				return 0;
			}
			WaitForEnter(input, output);
			ClearScreen(output);
		}
		//option 3 changes the current temperature
		else if (choice == 3) {
			ClearScreen(output);
			if (!ReadTemperature(input, output, temperature)) {
				return 0;
			}
			ClearScreen(output);
		}
		//option 4 displays the connections of a word
		else if (choice == 4) {
			ClearScreen(output);
			if (!ExploreWord(input, output, model)) {
				return 0;
			}
			WaitForEnter(input, output);
			ClearScreen(output);
		}
		//option 5 displays the training results again
		else if (choice == 5) {
			ClearScreen(output);
			ShowTrainingStats(output, corpus, model);
			WaitForEnter(input, output);
			ClearScreen(output);
		}
	}
}
//----------------------------------------------------------------------------------------------------------