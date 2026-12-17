# FrankenVerse Research

During the development of FrankenVerse, we used different resources to understand how language models work and how we could create a simple version using C++. Our research helped us connect programming concepts with probability, randomness, and literature.

## 1. Bigram Language Models

**Bigram Language Model: The Simplest Language Model, Built by Counting**

https://catsai.agency/en/learn/llm/4

This source helped us understand how a simple language model learns by counting words that appear together. We used these ideas to create our bigrams, store word frequencies, and predict the next word based on probability.

This is one of the main sources behind FrankenVerse.

## 2. Temperature

**Noble, J. — What is LLM Temperature? IBM.**

https://www.ibm.com/think/topics/llm-temperature

We used this article to understand how temperature affects the randomness of text generation. Based on this concept, we added a temperature option to our program.

A low temperature gives more chances to common word connections, while a high temperature allows more unexpected combinations. A temperature of 1 keeps the original learned frequencies.

## 3. Markov Chains

**Veritasium (2025). The Strange Math That Predicts (Almost) Anything.**

https://www.youtube.com/watch?v=KZeIEiBrT_w

This video was recommended as a resource to understand Markov chains and the history of predictive text.

The main idea is related to how FrankenVerse works, since our program uses the current word to predict the next one without knowing the meaning of the complete sentence.

## 4. Randomness in C++

**cplusplus.com — Shuffle a deck of cards**

https://cplusplus.com/forum/beginner/278929/

Used as a learning resource to understand random selection and explore how random numbers can be used with collections of data in C++.

## 5. C++ Book

**Programming: Principles and Practice Using C++ — Bjarne Stroustrup**

During the development of FrankenVerse, I also used this book written by Bjarne Stroustrup, the creator of C++.

I used it as an extra learning resource to review programming concepts and better understand the code used in our project.

**Reference:**

Stroustrup, B. *Programming: Principles and Practice Using C++*. Addison-Wesley.

https://www.stroustrup.com/books.html

## 6. C++ Documentation

We also consulted C++ documentation to understand some functions and data types that we were not familiar with.

| Topic | Reference |
|---|---|
| `long long` and data types | https://cplusplus.com/doc/tutorial/variables/ |
| `pow()` | https://cplusplus.com/reference/cmath/pow/ |
| `rand()` | https://cplusplus.com/reference/cstdlib/rand/ |
| `RAND_MAX` | https://cplusplus.com/reference/cstdlib/RAND_MAX/ |
| `ios::binary` | https://cplusplus.com/reference/fstream/ofstream/ofstream/ |
| `bad()` | https://cplusplus.com/reference/ios/ios/bad/ |
| `eof()` | https://cplusplus.com/reference/ios/ios/eof/ |

Some of these references are also included as comments in our source code to explain where the information comes from.

## 7. Generative AI Assistance

**OpenAI ChatGPT & Google Gemini**

During the development of FrankenVerse, we used ChatGPT and Gemini for explanations when we felt confused.

It helped us to understand unfamiliar C++ concepts from the book and our own code when doesnt work.

AI assistance references are included in the source code comments and research documentation for better clarification.

**Reference:**

- OpenAI. (2026). *ChatGPT* [Generative AI tools]. https://chatgpt.com/
- Google. (2026). *Gemini* [Generative AI tool]. https://gemini.google.com/

# ----------------------------------------------------------------------------------------------------------------------------

## 8. Additional C++ Learning Resources

The following resources are useful for reviewing the programming concepts and algorithms found in FrankenVerse.

### Maps and Iterators

**GeeksforGeeks,  Map in C++ STL**

https://www.geeksforgeeks.org/cpp/map-associative-containers-the-c-standard-template-library-stl/

Related to how our program stores words, frequencies, punctuation, and word connections.

**GeeksforGeeks, Traversing a Map in C++**

https://www.geeksforgeeks.org/cpp/traversing-a-map-or-unordered_map-in-cpp-stl/

Examples of how to go through a map using iterators and access its keys and values.

### Pointers and References

**GeeksforGeeks, Pointers and References in C++**

https://www.geeksforgeeks.org/cpp/pointers-and-references-in-c/

Related to how our generator accesses existing bigrams and vectors without creating copies of them.

### Constructor Initializer Lists

**GeeksforGeeks, When Do We Use Initializer List in C++?**

https://www.geeksforgeeks.org/cpp/when-do-we-use-initializer-list-in-c/

An extra resource for understanding how constructors initialize reference attributes, like the ones in our FVGenerator class.

### Linear Search

**GeeksforGeeks, Linear Search Algorithm**

https://www.geeksforgeeks.org/dsa/linear-search/

Examples of searching for an element by checking each position. This is the same basic search method used in our FindBond() function.

### Selection Sort
**GeeksforGeeks, Selection Sort**

https://www.geeksforgeeks.org/selection-sort/

Examples of sorting a list by repeatedly finding the largest or smallest element and placing it in order. We used this method in our ExploreWord() function to display next words from highest to lowest frequency.

### String Processing

**GeeksforGeeks, Processing Strings Using std::istringstream**

https://www.geeksforgeeks.org/cpp/processing-strings-using-stdistringstream/

Related to how our console reads and checks menu choices and temperature values.

**GeeksforGeeks, Tokenizing a String in C++**

https://www.geeksforgeeks.org/cpp/tokenizing-a-string-cpp/

Examples of separating text into smaller pieces, which is related to how FrankenVerse separates poems into words.

### Weighted Random Selection

**Stack Overflow, Weighted Random Numbers**

https://stackoverflow.com/questions/1761626/weighted-random-numbers

Examples of selecting random elements based on their weights. This concept is related to how FrankenVerse gives more chances to words with higher frequencies.

## Additional Language Model Resources

### Building Makemore, Andrej Karpathy

https://www.youtube.com/watch?v=PaCmpygFfXo

Source code:

https://github.com/karpathy/makemore

An example of building a simple language model by counting character connections and using probability to generate new text.

The idea is similar to FrankenVerse, but our program uses words instead of individual characters.

### Let's Build GPT, Andrej Karpathy

https://www.youtube.com/watch?v=kCc8FmEb1nY

An additional resource for understanding how simple language models are related to more complex models like GPT.

### Speech and Language Processing, Daniel Jurafsky and James H. Martin

https://web.stanford.edu/~jurafsky/slp3/

Chapter 3: N-gram Language Models.

An academic resource that explains language models, word probabilities, and how previous words can be used to predict the next word.

### Makemore in C++

https://github.com/kfish/makemore-cpp-2023

An example of a language model project implemented in C++.

## 9. Literary & Rhetorical Devices

**The Elements of Eloquence — Mark Forsyth**

The idea of adding rhetorical devices (such as anaphora, repeating the starting word across consecutive lines) to FrankenVerse was inspired by this book on classical rhetoric and poetic structure.

**Reference:**

- Forsyth, M. (2013). *The Elements of Eloquence: How to Turn the Perfect English Phrase*. Icon Books.
- Wikipedia. *Anaphora (rhetoric)*. https://en.wikipedia.org/wiki/Anaphora_(rhetoric)