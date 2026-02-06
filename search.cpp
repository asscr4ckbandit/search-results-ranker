// Do NOT add any other includes
#include <bits/stdc++.h>
// using namespace std;

#include "search.h"

// int poww [10] = {1, 37, 1369, 50653, 54044 , 39502, 61484, 34764, 26187, 128865}; // powers of 37, mod 140009
int powww[10] = {1, 3, 9, 27, 81, 243, 729, 2187, 6561, 19683};
int hashFun(string s, int size){
    long long int ans=0;    
    for(int i=size-1; i>=0; i--){
        ans = (ans+(s[size - 1 - i]/* *powww[(i%10)] */)) % 10000019;
    }
    return (int) ans;
}

int hashFunc(string s, int size){
    
    int ans = 0;
    int ind = 0;
    
    for(int i = size - 1; i>=0; i--){{
        ans+=(s[i]*powww[ind]);
        ind++;
    }

    }
    return ans;
}

SearchEngine::SearchEngine(){
    
}
SearchEngine::~SearchEngine(){

}



void SearchEngine::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence){
    vector <string> s;
    s.push_back(to_string(book_code));
    s.push_back(to_string(page));
    s.push_back(to_string(paragraph));
    s.push_back(to_string(sentence_no));
    s.push_back(sentence);
    vect.push_back(s);
    return;
}

Node* SearchEngine::search(string pattern, int& n_matches){
    // Implement your function here
    int sizz = pattern.size();
    Node* head = new Node();
    for(int i = 0; i<sizz; i++){
        pattern[i] = char(tolower(pattern[i]));
    }
    int pat_len = pattern.size(); 
    int pat = hashFun(pattern, pat_len);
    // cout<<pat<<endl;

    for(int i = 0; i<vect.size(); i++){
        int hashValue = 0;
        if(vect[i][4].size()>=pat_len){
            
            for(int k =0; k<vect[i][4].size()-pat_len + 1; k++){
                if(k==0){
                    for(int j=0; j<pat_len; j++){
                        hashValue=(hashValue + ((vect[i][4][j] /* * powww[(pattern_length - root->offsetValue - 1)%10] */)%10000019))%10000019;
                    }
                }
                else{
                    hashValue-=vect[i][4][k-1];
                    hashValue+=vect[i][4][k+pat_len-1];
                }
                if(hashValue==pat){
                    string pattt = "";
                    for(int m = 0; m<pat_len; m++){
                        pattt+=vect[i][4][k+m];
                    }
                    if (pattt==pattern){
                        Node* n = new Node(stoi(vect[i][0]), stoi(vect[i][1]), stoi(vect[i][2]), stoi(vect[i][3]), k);
                        if (n_matches==0){
                            head = n;
                            n_matches++;
                        }
                        else{
                            Node* neww = n;
                            neww->left = nullptr;
                            neww->right = head;
                            head->left = neww;
                            head = neww;
                            n_matches++;
                        }
                    }
                }

            }
        }
    }
    return head;
    
}