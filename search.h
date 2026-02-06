// Do NOT add any other includes
#include <string> 
#include <vector>
#include <iostream>
#include "Node.h" 
using namespace std;

struct TrieNode{
    bool endOfSentence = false;
    vector <TrieNode*> children;
    int key;
    TrieNode() : children(256, nullptr) {}
    
    // for endOfSentence node:
    int sentencesCount = -1;
    int book_codee;
    int page_number;
    int paragraph_number;
    int sentence_number;
    int offsetValue;

};

class SearchEngine {
private:
    // You can add attributes/helper functions here
    vector <vector<string>> vect;
    

public: 
    /* Please do not touch the attributes and 
    functions within the guard lines placed below  */
    /* ------------------------------------------- */
    TrieNode* root;
    SearchEngine();

    ~SearchEngine();

    void insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence);

    Node* search(string pattern, int& n_matches);

    /* -----------------------------------------*/
};