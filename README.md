# FrankenVerse

## About the project

FrankenVerse is a poetry generator made in C++ for our CSC 103 final project. The idea is to create a machine that learns from existing poems and uses that information to create new ones.

Our project explores how a machine can generate language using word connections, probability, and randomness without actually understanding the meaning of the words.

The name FrankenVerse is inspired by Frankenstein, because our program takes pieces of existing literary works and puts them together to create something new.

## How does it work?

### 1. Training the machine

First, the program reads our poetry files. These files contain a balanced selection of poems from two contrasting authors:

- Emily Dickinson
- H. P. Lovecraft

The program reads the poems, separates the words, and counts how many times two words appear together in order. It also learns the punctuation between them.

### 2. Learning word connections

Our program uses something called a bigram. A bigram is a connection between two consecutive words.
https://catsai.agency/en/learn/llm/4

For example, imagine our machine reads these lines:

```text
the night falls
the night comes
the night falls
```

The machine learns these connections:

| First word | Next word | Frequency |
|---|---|---:|
| the | night | 3 |
| night | falls | 2 |
| night | comes | 1 |

The machine saves these connections and their frequencies. Words that appear together more often have a higher chance of being selected at the default temperature.

### 3. Generating a poem

The user can enter a word or a complete phrase.

For example:

```text
I love the night
```

The machine takes the last word, `night`, and searches for its possible next words.

It selects a word based on the frequencies it learned. The selected word becomes the current word, and the process repeats.

The program generates at least 50 additional words and continues until reaching a sentence ending (`.`, `!`, or `?`, up to 64 words), formatting the result into four-line stanzas.

If the machine cannot find a connection, it can start again using the first word of a poem from our corpus.

### 4. Temperature

Temperature allows the user to control how predictable the generated poem will be.
https://www.ibm.com/think/topics/llm-temperature

- Low temperature: the machine prefers more common word connections.
- Temperature of 1: the machine uses the original learned frequencies.
- High temperature: less common words have more chances of being selected.

The temperature can be changed from 0.25 to 4.0.

A low temperature can sometimes make the machine repeat the same words, while a high temperature can create more unexpected combinations.

## Features

- Learn from two balanced poets (Emily Dickinson and H. P. Lovecraft).
- Generate at least 50 additional words and finish on sentence-ending punctuation.
- Learn and generate punctuation.
- Change the temperature.
- Explore word connections sorted by frequency.
- Display training statistics.
- Save generated poems into TXT files.
- Handle unknown words and invalid user input.
- Randomly apply poetic repetition (anaphora) when starting from a word in the corpus.

## Project structure

| File | Purpose |
|---|---|
| FVBigram | Stores connections between two words and their frequencies. |
| FVModel | Stores and searches the connections learned by the machine. |
| FVCorpus | Reads and processes the poetry files. |
| FVGenerator | Predicts words and generates new poems. |
| FVConsole | Handles the menu and user interaction. |
| main.cpp | Starts the program. |
| corpus/ | Contains our literary training files. |
| output/ | Contains the poems saved by the user. |

## Programming concepts

For this project, we use different concepts learned during our programming course:

- Classes and objects
- Constructors and getters
- Vectors and maps
- Pointers and references
- Linear search and other algorithms
- Loops and conditional statements
- Random number generation
- Reading and writing files

## Limitations

FrankenVerse does not understand the meaning of the words it generates. It only learns connections and frequencies from the poems.

Because of this, some poems may not make sense, and some words may repeat. This shows the difference between generating language and understanding it.

## How to run the project

1. Clone or download the repository.
2. Open the project folder in Visual Studio with C++ and CMake installed.
3. Build the FrankenVerse target.
4. Run the program.
5. Select an option from the menu.

## Research and references

Our research, literary sources, C++ documentation, and AI assistance are documented in [RESEARCH.md](RESEARCH.md), and in line code citations.

## Course

CSC 103, Final Project

The City College of New York

Fall 2026

Developed by Lillianeth R and Melvin S.