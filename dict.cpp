// Do NOT add any other includes
// #include <bits/stdc++.h>
#include "dict.h"
#include <fstream>
// #include <bits/stdc++.h>
using namespace std;



Dict::Dict(){
    // Implement your function here   
    storage2d = vector <vector <Nodee>> (10000019);
}

Dict::~Dict(){
    // Implement your function here   
}

void Dict::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence){
    // Implement your function here  
    string temp = "";
    for(char ch: sentence){
        
        if(isSeparator(ch)){
            
            if(temp!="") addWord(temp, book_code, page, paragraph);
            temp = "";
        }
        else{
            
            ch = char(tolower(ch));
            temp+=ch;
        }
    }
    if (temp!=""){
        addWord(temp, book_code, page, paragraph);
        temp = "";
    }
    return;
}

long long int Dict::get_word_count(string word){
    // Implement your function here  
    if (!doesExist(word)) return 0;
    else return getCount(word);
    
}



void Dict::dump_dictionary(string filename){
    ofstream file(filename);
    int i = 0;
    while(i<storage2d.size()){
        if (storage2d[i].size()>0){
            for (int j = 0;j < storage2d[i].size(); j++){
                file<<storage2d[i][j].word<<", "<<storage2d[i][j].count<<"\n";
            }
        }
        i++;
    }
    file.close();
    return;

}

// int main(){
//     Dict d;
//     d.insert_sentence(1, 1, 1, 1, "hello, man ssup");
    
//     cout<<d.get_word_count("man");
// }
