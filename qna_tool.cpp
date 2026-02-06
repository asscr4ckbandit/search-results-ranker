#include <assert.h>
#include <sstream>
#include "qna_tool.h"
#include <iostream>
using namespace std;


using namespace std;



QNA_tool::QNA_tool(){
    // Implement your function here  
    // dictionary for csv
    // separate dictionary for corpus...
    /* std::ifstream inputFile("unigram_freq.csv");

    if (!inputFile.is_open()) {
        std::cerr << "Error: Unable to open the CSV file." << std::endl;
    }

    

    std::string line;
    std::getline(inputFile, line); // Skip header line

    while (std::getline(inputFile, line)) {
        std::istringstream ss(line);
        std::string word, countStr;

        std::getline(ss, word, ',');
        std::getline(ss, countStr, ',');
        
        long long int count = std::stoll(countStr);
        
        // avlTree.insert(word, count);
        standard.addWord_withCount(word, count);
        
    }

    inputFile.close(); */


}

QNA_tool::~QNA_tool(){
    // Implement your function here  
}

struct HeapNode{
    // to store scores of top K paragraphs in heap
    int book_code;
    int page;
    int paragraph;
    double score;

    bool operator>(const HeapNode& other) const {
        return score > other.score;
    }
    bool operator<(const HeapNode& other) const {
        return score < other.score;
    }
    bool operator=(const HeapNode& other) const {
        return score == other.score;
    }

};

// template <typename T>
class minHeap{
public:
    // vector <T> heap;
    vector <HeapNode> heap;
    void heapifyDown(int index, int end_index){
        int left = 2*index+1;
        int right = 2*index+2;

        if(left>end_index) return;

        int minIndex = index;

        if(heap[minIndex] > heap[left]) minIndex = left;
        if(right<=end_index && heap[minIndex] > heap[right]) minIndex = right;

        if(minIndex!=index){
            int bc1 = heap[minIndex].book_code;
            int p1 = heap[minIndex].page;
            int pg1 = heap[minIndex].paragraph;
            double sc1 = heap[minIndex].score;

            heap[minIndex].book_code = heap[index].book_code;
            heap[minIndex].page = heap[index].page;
            heap[minIndex].paragraph = heap[index].paragraph;
            heap[minIndex].score = heap[index].score;

            heap[index].book_code = bc1;
            heap[index].page = p1;
            heap[index].paragraph = pg1;
            heap[index].score = sc1;
            heapifyDown(minIndex, end_index);
        }
    }
    void heapifyUp(int index){
        // for(auto x: heap){
        //         cout<<x.paragraph<<" ";
        //     }
        //     cout<<endl;
        if(index==0) return;
        int parentIndex = (index-1)/2;
        if(heap[parentIndex] > heap[index]){
            // cout<<parentIndex<<" "<<heap[parentIndex].score<<endl;
            // cout<<index<<" "<<heap[index].score<<endl;

            int bc1 = heap[parentIndex].book_code;
            int p1 = heap[parentIndex].page;
            int pg1 = heap[parentIndex].paragraph;
            double sc1 = heap[parentIndex].score;

            heap[parentIndex].book_code = heap[index].book_code;
            heap[parentIndex].page = heap[index].page;
            heap[parentIndex].paragraph = heap[index].paragraph;
            heap[parentIndex].score = heap[index].score;

            heap[index].book_code = bc1;
            heap[index].page = p1;
            heap[index].paragraph = pg1;
            heap[index].score = sc1;

            // HeapNode temp = heap[parentIndex];
            // heap[parentIndex] = heap[index];
            // heap[index] = temp;
            
            // cout<<parentIndex<<" "<<heap[parentIndex].score<<endl;
            // cout<<index<<" "<<heap[index].score<<endl;
            
            heapifyUp(parentIndex);
            // for(auto x: heap){
            //     cout<<x.paragraph<<" ";
            // }
            // cout<<endl;
        }
    }

    void heapifyVector(vector <HeapNode>& vect){
        heap = vect;
        int n = heap.size();

        for(int i = (n/2)-1; i>=0; i--){
            heapifyDown(i, heap.size()-1);
        }
        
    }
    
    void addToHeap(const HeapNode& number){
        heap.push_back(number);
        
        heapifyUp(heap.size()-1);
        
    }
    void addToHeapAndPopMin(const HeapNode& number){
        if(heap.empty()==false){
            heap[0].book_code = number.book_code;
            heap[0].page = number.page;
            heap[0].paragraph = number.paragraph;
            heap[0].score = number.score;
            heapifyDown(0, heap.size()-1);
        }
        else{
            heap.push_back(number);
        }
    }
    void heapSort(){
        // if(heap.size()==0) return NULL;
        // if(heap.size()==1){
        //     Node* neww = new Node(heap[0].book_code, heap[0].page, heap[0].paragraph, -7, -7);
        //     return neww;
        // }
        // std::sort(heap.begin(), heap.end());
        if(heap.size()<=1) return;

        for(int i = heap.size() - 1; i>0; i--){
            int bc1 = heap[0].book_code;
            int p1 = heap[0].page;
            int pg1 = heap[0].paragraph;
            double sc1 = heap[0].score;

            heap[0].book_code = heap[i].book_code;
            heap[0].page = heap[i].page;
            heap[0].paragraph = heap[i].paragraph;
            heap[0].score = heap[i].score;

            heap[i].book_code = bc1;
            heap[i].page = p1;
            heap[i].paragraph = pg1;
            heap[i].score = sc1;

            heapifyDown(0, i-1);
        }
    }
};


void QNA_tool::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence){
    // Implement your function here  
    corpusCountDict.insert_sentence(book_code, page, paragraph, sentence_no, sentence);
    // se.insert_sentence(book_code, page, paragraph, sentence_no, sentence);
    return;
}

double k = 2;
double s = 3; // k+1
double b = 0.75;
double one = 1;

double logarithm(int num){
    double count = -1;
    while ( num > 0 ) {
        count++;
        num = num >> 1;
    }
    return count;
}

void QNA_tool::query(string question, string filename){
    // Implement your function here  
    // std::cout << "Q: " << question << std::endl;
    // std::cout << "A: " << "Studying COL106 :)" << std::endl;
    Dict StemmedDict;
    cout<<"Stemmed Dictionary!"<<endl;
    int num_books = 98;

    for(int i = 1; i <= num_books; i++){

        std::cout << "Inserting book " << i << std::endl;

        std::string filename = "corpus/mahatma-gandhi-collected-works-volume-";
        filename += to_string(i);
        filename += ".txt";

        std::ifstream inputFile(filename);

        if (!inputFile.is_open()) {
            std::cerr << "Error: Unable to open the input file mahatma-gandhi." << std::endl;
            return;
        }

        std::string tuple;
        std::string sentence;


        while (std::getline(inputFile, tuple, ')') && std::getline(inputFile, sentence)) {
            // Get a line in the sentence
            tuple += ')';

            std::vector<int> metadata;    
            std::istringstream iss(tuple);

            // Temporary variables for parsing
            std::string token;

            // Ignore the first character (the opening parenthesis)
            iss.ignore(1);

            // Parse and convert the elements to integers
            while (std::getline(iss, token, ',')) {
                // Trim leading and trailing white spaces
                size_t start = token.find_first_not_of(" ");
                size_t end = token.find_last_not_of(" ");
                if (start != std::string::npos && end != std::string::npos) {
                    token = token.substr(start, end - start + 1);
                }
                
                // Check if the element is a number or a string
                if (token[0] == '\'') {
                    // Remove the single quotes and convert to integer
                    int num = std::stoi(token.substr(1, token.length() - 2));
                    metadata.push_back(num);
                } else {
                    // Convert the element to integer
                    int num = std::stoi(token);
                    metadata.push_back(num);
                }
            }

            // Now we have the string in sentence
            // And the other info in metadata
            // Add to the dictionary

            // Insert in the qna_tool
            StemmedDict.insert_stemmedSentence(paragraphScores, metadata[0], metadata[1], metadata[2], metadata[3], sentence);
        }

        inputFile.close();

    }
    
    int k = 5;
    Node* headTopK = NULL;
    vector <string> tokens = tokenize(question);
    int n = 98;
    for(int i = 0; i<tokens.size(); i++){
        tokens[i] = StemmedDict.stem.StemmedWord(tokens[i]);
    }
    
    minHeap heapp;
    long long int N = StemmedDict.paragraphs;
    StemmedDict.avgLen = (double(StemmedDict.totalWords))/ double(N);
    // heap to keep track of the top k paragraphs? check!
    
    for(string word: tokens){
        if(word=="good" || word=="a" || word=="of" || word=="in" || word=="on" || word=="the" || word=="at" || word=="for") continue;
        word = StemmedDict.stem.StemmedWord(word);
        // cout<<word<<" ";
        int hashValuee = StemmedDict.hashFunc(word);
        // long long int corpusFreq = 0;
        double score = 0; // *********************************************** IDF
        Nodee wordd;
        // wordd.count = -1;
        // long long int stdFreq = standard.getCount(word);
        // cout<<word<<" ";
        
        // cout<<StemmedDict.storage2d[hashValuee].size();
        for(int x = 0; x<StemmedDict.storage2d[hashValuee].size(); x++){ // Nodee x:corpusCountDict.storage2d[hashValuee]
            
            if (StemmedDict.storage2d[hashValuee][x].word == word){
                
                if(StemmedDict.storage2d[hashValuee][x].score==-2){
                    double DF = double(StemmedDict.storage2d[hashValuee][x].DF);
                    // cout<<"DF: "<<DF<<endl;
                    
                    // double N = double(StemmedDict.paragraphs);
                    
                    // cout<<"N: "<<N<<endl;
                    // cout<<"total words: "<<StemmedDict.totalWords<<endl;
                    // 
                    // cout<<"hii"<<endl;
                    int x = (N-DF + 0.5);
                    int y = (DF + 0.5);
                    // cout<<"hii"<<endl;
                    // wordd.count = StemmedDict.storage2d[hashValuee][x].count;
                    // cout<<word<<" "<<corpusFreq<<" "<<stdFreq<<endl;
                    // cout<<"heyy"<<endl;
                    score = logarithm(x) - logarithm(y);
                    // cout<<"score: "<<score<<endl;
                    // cout<<word<<" "<<corpusFreq<<" "<<score<<endl;
                    
                    
                    // cout<<score<<endl;
                    StemmedDict.storage2d[hashValuee][x].score = score;
                    
                }
                else{
                    // cout<<"hey"<<endl;
                    // corpusFreq = StemmedDict.storage2d[hashValuee][x].count;
                    // wordd.count = StemmedDict.storage2d[hashValuee][x].count;
                    score = StemmedDict.storage2d[hashValuee][x].score;
                }
                // if(word=="are") cout<<"yo "<<x.instances.size()<<endl;
                // cout<<word<<endl;
                bool first = true;
                int prevHash = -1;
                int TF = 0;
                
                //**************************************************************************
                for(vector<int>& instancess: StemmedDict.storage2d[hashValuee][x].instances){
                    // if(word=="ramsai") cout<<"say cheeeeeeeeeeeeeeeeeeeeeeeeeeeeese"<<endl;
                    int hass = paragraphScores.hashFuncParagraph(instancess);
                    double scoree;
                    bool found = false;
                    // cout<<"lessgo "<<paragraphScores.storage2d[hass].size()<<endl;
                    for(int inst = 0; inst< paragraphScores.storage2d[hass].size(); inst++){ // Nodee inst: paragraphScores.storage2d[paraHash]
                        if(paragraphScores.storage2d[hass][inst].book_code == instancess[0] && paragraphScores.storage2d[hass][inst].page == instancess[1] && paragraphScores.storage2d[hass][inst].paragraph == instancess[2]){

                                    // paragraphScores.storage2d[hass][inst].paraScore+=score;
                                    // if(word=="ramsai")cout<<"yooooooooooooooooooooooooooooooooo"<<endl;
                                    if(first){
                                        prevHash = hass;
                                        TF = 1;
                                        paragraphScores.storage2d[hass][inst].TF = TF;
                                        first = false;
                                    }
                                    else{
                                        if(hass==prevHash){
                                            TF++;
                                            paragraphScores.storage2d[hass][inst].TF = TF;
                                        }
                                        else{
                                            TF = 1;
                                            prevHash = hass;
                                            paragraphScores.storage2d[hass][inst].TF = TF;
                                        }
                                    }
                                    
                                    
                                    scoree = score*((s * double(paragraphScores.storage2d[hass][inst].TF))/(double(paragraphScores.storage2d[hass][inst].TF) + k*(one - b + (b*(paragraphScores.storage2d[hass][inst].lengthDoc))/StemmedDict.avgLen)));
                                    paragraphScores.storage2d[hass][inst].paraScore += scoree;

                                    found = true;
                                    bool foundInHeap = false;

                                    
                                    for(int nodeIndex = 0; nodeIndex < heapp.heap.size(); nodeIndex++){
                                        if (heapp.heap[nodeIndex].book_code == paragraphScores.storage2d[hass][inst].book_code && heapp.heap[nodeIndex].page == paragraphScores.storage2d[hass][inst].page && heapp.heap[nodeIndex].paragraph == paragraphScores.storage2d[hass][inst].paragraph){
                                            heapp.heap[nodeIndex].score = paragraphScores.storage2d[hass][inst].paraScore;
                                            foundInHeap = true;
                                            heapp.heapifyDown(nodeIndex, heapp.heap.size()-1);
                                        }
                                    }
                                    if(foundInHeap==false){
                                        
                                        
                                        if(heapp.heap.size()<k){
                                            
                                            HeapNode node;
                                            node.book_code = paragraphScores.storage2d[hass][inst].book_code;
                                            node.page = paragraphScores.storage2d[hass][inst].page;
                                            node.paragraph = paragraphScores.storage2d[hass][inst].paragraph;
                                            node.score = paragraphScores.storage2d[hass][inst].paraScore;
                                            heapp.addToHeap(node);

                                        }
                                        else{
                                            if(heapp.heap[0].score < paragraphScores.storage2d[hass][inst].paraScore){
                                                
                                                HeapNode node;
                                                node.book_code = paragraphScores.storage2d[hass][inst].book_code;
                                                node.page = paragraphScores.storage2d[hass][inst].page;
                                                node.paragraph = paragraphScores.storage2d[hass][inst].paragraph;
                                                node.score = paragraphScores.storage2d[hass][inst].paraScore;
                                                heapp.addToHeapAndPopMin(node);
                                                // if(word=="are") cout<<heapp.heap[0].score<<endl;
                                            }
                                        }
                                    }
                                
                            
                        }
                    }
                    // if(found==false){
                    //     // if(word=="ramsai") cout<<"wtffffffffffffffffffffffff"<<endl;
                    //     Nodee neww;

                    //     neww.book_code = instancess[0];
                    //     neww.page = instancess[1];
                    //     neww.paragraph = instancess[2];
                    //     // scoree = score*((s * double(1))/(double(1) + k*(one - b + (b*(paragraphScores.storage2d[hass][inst].wordCount))/StemmedDict.avgLen)));
                    //     neww.paraScore = scoree;
                    //     neww.TF = 1;
                        
                        
                    //     paragraphScores.storage2d[hass].push_back(neww);

                        
                    //     // cout<<node.score<<endl;
                    //     if(heapp.heap.size()<k){
                    //         HeapNode node;
                    //         node.book_code = instancess[0];
                    //         node.page = instancess[1];
                    //         node.paragraph = instancess[2];
                    //         node.score = scoree;
                            
                    //         heapp.addToHeap(node);

                    //     }
                    //     else{
                    //         if(heapp.heap[0].score < score){
                    //             HeapNode node;
                    //             node.book_code = instancess[0];
                    //             node.page = instancess[1];
                    //             node.paragraph = instancess[2];
                    //             node.score = scoree;
                    //             heapp.addToHeapAndPopMin(node);
                    //         }
                    //     }
                    // }
                    

                    
                    // if(word=="ramsai")cout<<"TF "<<TF<<endl;
                }
                
                // can we keep updating the score with each insertion in dictionary?
                break;
            }
        

        }
        // cout<<score<<endl;
    }
    // for(HeapNode x: heapp.heap){
    //     cout<<x.book_code<<" "<<x.page<<endl;
    // }
    // cout<<"hi"<<endl;
    heapp.heapSort();
    // cout<<heapp.heap.size()<<endl;
    
    

    Node* curr = NULL;
    for(HeapNode node: heapp.heap){
        // cout << "helloww " << node.score<<endl;
        Node* neww = new Node(node.book_code, node.page, node.paragraph, -5, -5);
        if(headTopK==NULL){
            headTopK = neww;
            curr = neww;
        }
        else{
            curr->right = neww;
            neww->left = curr;
            curr = neww;
        }
    }
    curr->right = NULL;
    string API = "INSERT_KEY";
    query_llm(filename, headTopK, k, API, question);
    cout<<StemmedDict.totalWords<<endl;
    return;
    
    // return headTopK;




    
}

std::string QNA_tool::get_paragraph(int book_code, int page, int paragraph){
    cout << "Book_code: " << book_code << " Page: " << page << " Paragraph: " << paragraph << endl;
    
    std::string filename = "corpus/mahatma-gandhi-collected-works-volume-";
    filename += to_string(book_code);
    filename += ".txt";

    std::ifstream inputFile(filename);

    std::string tuple;
    std::string sentence;

    if (!inputFile.is_open()) {
        std::cerr << "Error: Unable to open the input file " << filename << "." << std::endl;
        exit(1);
    }

    std::string res = "";

    while (std::getline(inputFile, tuple, ')') && std::getline(inputFile, sentence)) {
        // Get a line in the sentence
        tuple += ')';

        int metadata[5];
        std::istringstream iss(tuple);

        // Temporary variables for parsing
        std::string token;

        // Ignore the first character (the opening parenthesis)
        iss.ignore(1);

        // Parse and convert the elements to integers
        int idx = 0;
        while (std::getline(iss, token, ',')) {
            // Trim leading and trailing white spaces
            size_t start = token.find_first_not_of(" ");
            size_t end = token.find_last_not_of(" ");
            if (start != std::string::npos && end != std::string::npos) {
                token = token.substr(start, end - start + 1);
            }
            
            // Check if the element is a number or a string
            if (token[0] == '\'') {
                // Remove the single quotes and convert to integer
                int num = std::stoi(token.substr(1, token.length() - 2));
                metadata[idx] = num;
            } else {
                // Convert the element to integer
                int num = std::stoi(token);
                metadata[idx] = num;
            }
            idx++;
        }

        if(
            (metadata[0] == book_code) &&
            (metadata[1] == page) &&
            (metadata[2] == paragraph)
        ){
            res += sentence;
        }
    }

    inputFile.close();
    return res;
}

void QNA_tool::query_llm(string filename, Node* root, int k, string API_KEY, string question){

    // first write the k paragraphs into different files
    // cout<<"hi"<<endl;
    Node* traverse = root;
    int num_paragraph = 0;
    while(num_paragraph < k){
        // cout<<num_paragraph<<endl;
        assert(traverse != nullptr);
        string p_file = "paragraph_";
        p_file += to_string(num_paragraph);
        p_file += ".txt";
        // delete the file if it exists
        remove(p_file.c_str());
        ofstream outfile(p_file);
        string paragraph = get_paragraph(traverse->book_code, traverse->page, traverse->paragraph);
        assert(paragraph != "$I$N$V$A$L$I$D$");
        outfile << paragraph;
        outfile.close();
        traverse = traverse->right;
        num_paragraph++;
    }

    // write the query to query.txt
    ofstream outfile("query.txt");
    outfile << "These are the excerpts from Mahatma Gandhi's books.\nOn the basis of this, ";
    outfile << question;
    // You can add anything here - show all your creativity and skills of using ChatGPT
    outfile.close();
 
    // you do not need to necessarily provide k paragraphs - can configure yourself

    // python3 <filename> API_KEY num_paragraphs query.txt
    string command = "python3 ";
    command += filename;
    command += " ";
    command += API_KEY;
    command += " ";
    command += to_string(k);
    command += " ";
    command += "query.txt";

    system(command.c_str());
    return;
}

int main(){
    QNA_tool qna;
    qna.query("depression?", "hello.txt");   
}
