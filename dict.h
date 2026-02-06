// Do NOT add any other includes
#include <string> 
#include <vector>
#include <iostream>
// dummy sentence parameters = -3, dummy score = -2, dummy para score = -4, dummy Node sentence number and offset = -5; heapsort dummy = -7
// doc length dummy = -7
using namespace std;
class PorterStemmer{
public:
    string word;
    bool isVowel(string wordd, int index){
        if(wordd[index]=='a') return true;
        else if(wordd[index]=='e') return true;
        else if(wordd[index]=='i') return true;
        else if(wordd[index]=='o') return true;
        else if(wordd[index]=='u') return true;
        else if(wordd[index]=='y'){
            if(!isVowel(wordd, index-1)) return true;
            else false;
        }
        else return false;

    }
    int calc_m(string& wordd){
        int m=0;
        int i = 0;
        while(i<wordd.size() && !isVowel(wordd, i)) i++;
        bool lastVowel = false;
        while(i<wordd.size()){
            if(lastVowel==true){
                if(!isVowel(wordd, i)) {
                    m++;
                    lastVowel = false;
                }
            }
            else{
                if(isVowel(wordd, i)){
                    lastVowel = true;
                }
            }
            i++;
        }
        return m;

    }
    string StemmedWord(string& worddd){
        word = worddd;
        step1A();
        step1B();
        step1C();
        step2();
        step3();
        step4();
        step5a();
        step5b();
        return word;

    }
    void step1A(){
        int size = word.size();
        if(word.size()>=4){
            if(word[size-1]=='s' && word[size-2]=='e' && word[size-3]=='s' && word[size-4]=='s'){
                word = word.substr(0, size-2);
                return;
            }
        }
        if(size>=3){
            if(word[size-1]=='s' && word[size-2]=='e' && word[size-3]=='i'){
                word = word.substr(0, size-2);
                return;
            }
        }
        if(size>=2){
            if(word[size-1]=='s' && word[size-2]=='s'){
                return;
            }
        }
        if(size>=1){ // ******************************************************** else if?
            if(word[size-1]=='s'){
                word = word.substr(0, size-1);
                return;
            }
        }
        return;
    }

    void step1B(){
        int size = word.size();
        
            if(size>=3){
                if(word[size-1]=='d' && word[size-2]=='e' && word[size-3]=='e'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size-1);
                        return;
                    }
                }
            }
        
         //***********************************************************************
        bool subcondn = false;
        bool cond1=false;
        if(word[size-1]=='d' && word[size-2]=='e'){
            bool condn = false;
            for(int i = 0; i <size-2; i++){
                if(isVowel(word, i)){
                    condn = true;
                    break;
                }
            }
            if(condn){
                word = word.substr(0, size-2);
                subcondn = true;
                cond1 = true;
                
            }
        }
        if(!cond1){
            if(word[size-1]=='g' && word[size-2]=='n' && word[size-3]=='i'){
                bool condn = false;
                for(int i = 0; i <size-3; i++){
                    if(isVowel(word, i)){
                        condn = true;
                        break;
                    }
                }
                if(condn){
                    word = word.substr(0, size-3);
                    subcondn = true;
                    
                }
            }
        }
        if(subcondn){
            size = word.size();
            if(size>=2){
                if(word[size-1]=='t' && word[size-2]=='a'){
                    word +="e";
                    return;
                }
            }
            if(size>=2){
                if(word[size-1]=='l' && word[size-2]=='b'){
                    word +="e";
                    return;
                }
            }
            if(size>=2){
                if(word[size-1]=='z' && word[size-2]=='i'){
                    word +="e";
                    return;
                }
            }
            if(size>=2){
                if(word[size-1]!='l' && word[size-1]!='s' && word[size-1]!='z'){
                    if(!isVowel(word, size-1)){
                        if(word[size-1]==word[size-2]){
                            word = word.substr(0, size-1);
                            return;
                        }
                    }
                }
            }
            if(size>=3){
                if(cvcEnd()){
                    
                    if(calc_m(word)==1){
                        word+="e";
                        return;
                    }
                }
            }

        }

        
    }

    void step1C(){
        int size = word.size();
        if(size>=2){
            if(word[size-1]=='y'){
                for(int i=0; i<size-1; i++){
                    if(isVowel(word, i)){
                        word[size-1] = 'i';
                        return;
                    }
                }
            }
        }
    }
    
    void step2(){
        
            int size = word.size();
            if(size>=7){
                if(word[size-7]=='a' && word[size-6]=='t' && word[size-5]=='i' && word[size-4]=='o' && word[size-3]=='n' && word[size-2]=='a' && word[size-1]=='l'){
                    string wordd = word.substr(0, size-7);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 5);
                        word+="e";
                        return;
                    }
                }
            }
            if(size>=6){
                if(word[size-6]=='t' && word[size-5]=='i' && word[size-4]=='o' && word[size-3]=='n' && word[size-2]=='a' && word[size-1]=='l'){
                    string wordd = word.substr(0, size-6);
                    
                    if(calc_m(wordd)){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='e' && word[size-3]=='n' && word[size-2]=='c' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 1);
                        word+="e";
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='a' && word[size-3]=='n' && word[size-2]=='c' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 1);
                        word+="a";
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='i' && word[size-3]=='z' && word[size-2]=='e' && word[size-1]=='r'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 1);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='a' && word[size-3]=='b' && word[size-2]=='l' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word[size-1]='e';
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='a' && word[size-3]=='l' && word[size-2]=='l' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='e' && word[size-4]=='n' && word[size-3]=='t' && word[size-2]=='l' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='e' && word[size-2]=='l' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='o' && word[size-4]=='u' && word[size-3]=='s' && word[size-2]=='l' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=7){
                if(word[size-7]=='i' && word[size-6]=='z' && word[size-5]=='a' && word[size-4]=='t' && word[size-3]=='i' && word[size-2]=='o' && word[size-1]=='n'){
                    string wordd = word.substr(0, size-7);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 5);
                        word+="e";
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='a' && word[size-4]=='t' && word[size-3]=='i' && word[size-2]=='o' && word[size-1]=='n'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        word+="e";
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='a' && word[size-3]=='t' && word[size-2]=='o' && word[size-1]=='r'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 2);
                        word+="e";
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='a' && word[size-4]=='l' && word[size-3]=='i' && word[size-2]=='s' && word[size-1]=='m'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=7){
                if(word[size-7]=='i' && word[size-6]=='v' && word[size-5]=='e' && word[size-4]=='n' && word[size-3]=='e' && word[size-2]=='s' && word[size-1]=='s'){
                    string wordd = word.substr(0, size-7);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=7){
                if(word[size-7]=='f' && word[size-6]=='u' && word[size-5]=='l' && word[size-4]=='n' && word[size-3]=='e' && word[size-2]=='s' && word[size-1]=='s'){
                    string wordd = word.substr(0, size-7);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=7){
                if(word[size-7]=='o' && word[size-6]=='u' && word[size-5]=='s' && word[size-4]=='n' && word[size-3]=='e' && word[size-2]=='s' && word[size-1]=='s'){
                    string wordd = word.substr(0, size-7);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='a' && word[size-4]=='l' && word[size-3]=='i' && word[size-2]=='t' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='i' && word[size-4]=='v' && word[size-3]=='i' && word[size-2]=='t' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        word+="e";
                        return;
                    }
                }
            }
            if(size>=6){
                if(word[size-6]=='b' && word[size-5]=='i' && word[size-4]=='l' && word[size-3]=='i' && word[size-2]=='t' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-6);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 5);
                        word+="le";
                        return;
                    }
                }
            }
            
        
    }
    
    void step3(){
        
            int size = word.size();
            if(size>=5){
                if(word[size-5]=='i' && word[size-4]=='c' && word[size-3]=='a' && word[size-2]=='t' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='a' && word[size-4]=='t' && word[size-3]=='i' && word[size-2]=='v' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 5);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='a' && word[size-4]=='l' && word[size-3]=='i' && word[size-2]=='z' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='i' && word[size-4]=='c' && word[size-3]=='i' && word[size-2]=='t' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='i' && word[size-3]=='c' && word[size-2]=='a' && word[size-1]=='l'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='f' && word[size-2]=='u' && word[size-1]=='l'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='n' && word[size-3]=='e' && word[size-2]=='s' && word[size-1]=='s'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>0){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
        
    }
    void step4(){
        
            
            int size = word.size();
            if(size>=2){
                if(word[size-2]=='a' && word[size-1]=='l'){
                    string wordd = word.substr(0, size-2);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='a' && word[size-3]=='n' && word[size-2]=='c' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='e' && word[size-3]=='n' && word[size-2]=='c' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=2){
                if(word[size-2]=='e' && word[size-1]=='r'){
                    string wordd = word.substr(0, size-2);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=2){
                if(word[size-2]=='i' && word[size-1]=='c'){
                    string wordd = word.substr(0, size-2);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='a' && word[size-3]=='b' && word[size-2]=='l' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='i' && word[size-3]=='b' && word[size-2]=='l' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='a' && word[size-2]=='n' && word[size-1]=='t'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=5){
                if(word[size-5]=='e' && word[size-4]=='m' && word[size-3]=='e' && word[size-2]=='n' && word[size-1]=='t'){
                    string wordd = word.substr(0, size-5);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 5);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='m' && word[size-3]=='e' && word[size-2]=='n' && word[size-1]=='t'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 4);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='e' && word[size-2]=='n' && word[size-1]=='t'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='s' && word[size-3]=='i' && word[size-2]=='o' && word[size-1]=='n'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=4){
                if(word[size-4]=='t' && word[size-3]=='i' && word[size-2]=='o' && word[size-1]=='n'){
                    string wordd = word.substr(0, size-4);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=2){
                if(word[size-2]=='o' && word[size-1]=='u'){
                    string wordd = word.substr(0, size-2);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 2);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='i' && word[size-2]=='s' && word[size-1]=='m'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='a' && word[size-2]=='t' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='i' && word[size-2]=='t' && word[size-1]=='i'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='o' && word[size-2]=='u' && word[size-1]=='s'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='i' && word[size-2]=='v' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }
            if(size>=3){
                if(word[size-3]=='i' && word[size-2]=='z' && word[size-1]=='e'){
                    string wordd = word.substr(0, size-3);
                    if(calc_m(wordd)>1){
                        word = word.substr(0, size - 3);
                        return;
                    }
                }
            }

        
    }

    void step5a(){
        int size = word.size();
        int m = calc_m(word);
        if(m>1){
            
            if(size>=1){
                if(word[size-1]=='e'){
                    word = word.substr(0, size-1);
                    return;
                }
            }
        }
        if(m==1){
            if(size>=1){
                if(word[size-1]=='e'){
                    if(!cvcEnd()){
                        word = word.substr(0, size-1);
                    }
                }
            }
        }

    }

    void step5b(){
        int size = word.size();
        int m = calc_m(word);
        if(m>1){
            if(size>=2){
                if(word[size-1]=='l' && word[size-2]=='l'){
                    word = word.substr(0, size-1);
                }
            }
        }
    }

    bool cvcEnd(){
        int size = word.size();
        if(size>=3){
            if(word[size-1]!='w' && word[size-1]!='x' && word[size-1]!='y'){
                if(!isVowel(word, size - 1)){
                    if(isVowel(word, size - 2)){
                        if(!isVowel(word, size - 3)){
                            return true;
                        }
                    }
                }
            }
        }
        return false;
    }

};
struct Nodee{
    string word;
    long long int count;
    double score = -2; 
    double paraScore = -4; 
    // para:
    long long int lengthDoc = -6;
    long long int TF = 0;
    bool first;
    long long int DF = 0;
    long long int prevHash = 0;
    long long int wordCount = 0;
    // how to connect paragraph and word dicts, cuz we have to update para dict with each word entry;

    vector <vector<int>> instances;
    // for paragraph scores:
    int book_code = -3;
    int page = -3;
    int paragraph = -3;
    int sentence_no = -3;
    // int offset;

};
class Dict {
private:
    // You can add attributes/helper functions here
    
    int poww [10] = {1, 37, 1369, 50653, 54044 , 39502, 61484, 34764, 26187, 128865};
    char separators[15] = {' ', '.', ',', '-', ':', '!', '"', '\'', '(', ')', '?', '[', ']', ';', '@'};
    
    

public: 
    /* Please do not touch the attributes and 
    functions within the guard lines placed below  */
    /* ------------------------------------------- */
    long long int paragraphs = 0;
    double avgLen = 0;
    long long int totalWords = 0;
    bool first = true;
    int prev = -10;
    vector<vector<Nodee>>storage2d;
    PorterStemmer stem;
    Dict();

    ~Dict();

    void insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence);

    long long int get_word_count(string word);

    void dump_dictionary(string filename);

    /* -----------------------------------------*/
    
    void insert_stemmedSentence(Dict& paragraphScores, int book_code, int page, int paragraph, int sentence_no, string sentence){
        string temp = "";
        for(char ch: sentence){
            
            if(isSeparator(ch)){
                
                if(temp!="") addStemmedWord(paragraphScores, temp, book_code, page, paragraph);
                temp = "";
            }
            else{
                
                ch = char(tolower(ch));
                temp+=ch;
            }
        }
        if (temp!=""){
            addStemmedWord(paragraphScores, temp, book_code, page, paragraph);
            temp = "";
        }
        return;
    }
    void addWord_withCount(string word, long long int count){
        int hashh = hashFunc(word);
        
            Nodee a;
            a.count = count;
            a.word = word;
            storage2d[hashh].push_back(a);
        
        return;
    }

    bool isSeparator(char x){
        for (int i = 0; i<15;i++){
            if (separators[i]==x){
                return true;
            }
        }
        return false;
    }

    int hashFunc(std::string id) {

        long long int ans=0;
        for(int i=0; i<id.size(); i++){
            ans = (ans+(id[i]*poww[(i%10)])) % 10000019;
        }
        return (int) ans;
     // Placeholder return value
    }
    int hashFuncParagraph(vector <int>& paraInstance) {

        long long int ans=0;
        for(int i=paraInstance.size()-1; i>=0; i--){
            ans = (ans+(paraInstance[i]*poww[(i%10)])) % 10000019;
        }
        return (int) ans;
     // Placeholder return value
    }

    // void insertWord(std::string word){
    //     int hashh = hashFunc(word);
    //     Nodee a;
    //     a.count = 1;
    //     a.word = word;
    //     storage2d[hashh].push_back(a);
    // }

    bool doesExist(std::string word){
        int hashh = hashFunc(word);
        for(Nodee Nodeee: storage2d[hashh]){
            if (Nodeee.word == word){
                return true;
            }
        }
        return false;
    }

    // void increment(std::string word) {
    //     int hashh = hashFunc(word);
    //     for(int i = 0;i<storage2d[hashh].size();i++){
    //         if (storage2d[hashh][i].word == word){
    //             storage2d[hashh][i].count+=1;
    //             break;
    //         }
    //     }
    // }
    
    void addWord(std::string word, int book_code, int page, int paragraph){
        int hashh = hashFunc(word);
        bool found = false;
        for(int i = 0;i<storage2d[hashh].size();i++){
            if (storage2d[hashh][i].word == word){
                storage2d[hashh][i].count+=1;
                vector <int> inst = {book_code, page, paragraph};
                storage2d[hashh][i].instances.push_back(inst);
                found = true;
                break;
            }
        }
        if(found==false){
            Nodee a;
            a.count = 1;
            a.word = word;
            vector <int> inst = {book_code, page, paragraph};
            a.instances.push_back(inst);
            storage2d[hashh].push_back(a);
        }
        return;

    }
    void addStemmedWord(Dict& paragraphScores, std::string word, int book_code, int page, int paragraph){
        totalWords++;
        // cout<<word<<" ";
        word = stem.StemmedWord(word);
        // cout<<word<<endl;
        int hashh = hashFunc(word);
        bool found = false;
        
        
        vector <int> inst = {book_code, page, paragraph};
        int paraHash = hashFuncParagraph(inst);
        for(int inst = 0; inst<paragraphScores.storage2d[paraHash].size();inst++){
            if(paragraphScores.storage2d[paraHash][inst].book_code == book_code && paragraphScores.storage2d[paraHash][inst].page == page && paragraphScores.storage2d[paraHash][inst].paragraph == paragraph){
                paragraphScores.storage2d[paraHash][inst].wordCount++;
                found = true;
            }
        }
        if(found==false){
            Nodee neww;
            neww.book_code = book_code;
            neww.page = page;
            neww.paragraph = paragraph;
            neww.wordCount = 1;
            paragraphScores.storage2d[paraHash].push_back(neww);
        }
        
        
            if(paraHash!=prev){
                // cout<<"hahahaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa "<<paragraphs<<endl;
                paragraphs++;
                prev = paraHash;
            }
        

        
        
        bool found1 = false;
        
        long long int hashhh = hashFuncParagraph(inst);
        for(int i = 0;i<storage2d[hashh].size();i++){
            if (storage2d[hashh][i].word == word){
                
                if(storage2d[hashh][i].prevHash==hashhh){
                    storage2d[hashh][i].instances.push_back(inst);
                }
                else{
                    storage2d[hashh][i].DF++;
                    storage2d[hashh][i].prevHash==hashhh;
                    storage2d[hashh][i].instances.push_back(inst);
                }
                found1 = true;
                break;
            }
        }
        // cout<<found1<<endl;
        if(found1==false){
            // if(word=="ramsai")cout<<"ssup"<<endl;
            Nodee a;
            a.count = 1;
            a.word = word;
            a.DF = 1;
            
            a.prevHash = hashhh;
            a.instances.push_back(inst);
            storage2d[hashh].push_back(a);
        }
        // if(word=="ramsai") cout<<"yo"<<endl;
        return;

    }

    long long int getCount(std::string word) {
        int hashh = hashFunc(word);
        for(Nodee x:storage2d[hashh]){
            if (x.word == word){
                return x.count;
            }
        }
        return -1; // Placeholder return value
    }

};