#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>
#include <utility>

// Merging

void merge_vectors_int(const std::vector<int>& v1, const std::vector<int>& v2, std::vector<int>& merged){
    int i = 0; 
    int j = 0;
    while (i < v1.size() && j < v2.size()) {
        if (v1[i] < v2[j]) {
            merged.push_back(v1[i]);
            i++;
        } 
        else if (v1[i] > v2[j]) {
            merged.push_back(v2[j]);
            j++; 
        } 
        else { //v1[i] == v2[j]
            merged.push_back(v1[i]);
            merged.push_back(v2[j]); 
            i++;
            j++;
        }
    }
    
    // if there are still elements left in v1, these are all greater than the existing elements in merged and since they are already sorted, add them all to merged
    while (i < v1.size()) {
        merged.push_back(v1[i]);
        i++;
    }
    
    // same operation to the remaining elements in v2
    while (j < v2.size()) {
        merged.push_back(v2[j]);
        j++;
    }
}

int main(){

    std::vector<int> v1;
    std::vector<int> v2;
    std::vector<int> out;

    std::vector<int> expected_output;

    v1 = {1, 3, 5, 6};
    v2 = {4, 6, 10};
    expected_output = {1, 3, 4, 5, 6, 6, 10};

    merge_vectors_int(v1, v2, out);

    if(out == expected_output){
        std::cout << "passed" << std::endl;
    }
    else{
        std::cout << "not passed" << std::endl;
    }
}


// Counting occurrences

int main(){

    std::vector<std::string> content;
    std::vector<std::string> tofind;
    std::vector<int> count;

    std::ifstream infile1;
    std::ifstream infile2;
    std::ofstream outfile;

    std::string tmp;

    infile1.open("text.txt");
    infile2.open("words.txt");
    outfile.open("count.txt");

    if(!infile1.is_open() || !infile2.is_open() || !outfile.is_open()){ 
        std::cout << "error opening file" << std::endl;
    }

    while (infile1 >> tmp){
        content.push_back(tmp);
    }
    while (infile2 >> tmp){
        tofind.push_back(tmp);
    }

    for (int i=0; i<tofind.size(); i++){
        count.push_back(0);
    }

    for (int i=0; i<content.size(); i++){
        for (int j=0; j<tofind.size(); j++){
            if (content[i] == tofind[j] )
            count[j]++;
        }
    }

    for (int i=0; i<count.size(); i++){
        std::cout << tofind[i] << ": " << count[i] << std::endl;
    }

    infile1.close();
    infile2.close();
    outfile.close();
}

// translating

int main(){
    std::vector<std::string> ad;
    std::vector<std::string> trans;
    std::vector<std::string> real;

    std::ifstream ad1;
    std::ifstream trans1;

    std::ofstream outfile;

    std::string tmp;

    int j;
    bool flag;

    ad1.open("ads.txt");
    trans1.open("translate.txt");
    outfile.open("plaintext.txt");

    if(!ad1.is_open() || !trans1.is_open() || !outfile.is_open()){ 
        std::cout << "error opening file" << std::endl;
    }

    while (ad1 >> tmp){
        ad.push_back(tmp);
    }
    while (trans1 >> tmp){
        trans.push_back(tmp);
    }
    for (int i=0; i<ad.size(); i++){
        flag = false;
        j=0;

        while (flag == false && j < trans.size()){
            if (ad[i] == trans[j]){
                real.push_back(trans[j+1]);
                flag = true;
            } 
            else{
                j++;
            }
        }
        if (flag == false){
            real.push_back(ad[i]);
        }            
    }

    for (int i=0; i<real.size(); i++){
        std::cout << real[i] << " ";
    }
}

// palindromes

std::string char_to_string(char c){
    std::string s;
    s.push_back(c);
    return s;
}

bool is_palindrome(std::string s){
    std::vector<std::string> forward;
    bool flag = true;

    for (int i=0; i<s.size(); i++){
        if (char_to_string(s[i]) != " "){
            forward.push_back(char_to_string(s[i]));
        }
    }
    
    for (int i=0; i<(forward.size()/2); i++){
        if (forward[i] != forward[forward.size()-1-i]){
                return false;
        }       
    }
    return true;
}

int main(){

    std::vector<std::pair<std::string, bool>> test_cases = 
    {
        {"a man a plan a canal panama", true}, 
        {"a man plan a canal panama", false},
        {"a toyota", true},
        {"never odd or even", true},
        {"never even or odd", false}
    };

    for(int i = 0; i < test_cases.size(); i++){

        bool test = is_palindrome(test_cases[i].first);

        if(test == test_cases[i].second){
            std::cout << "passed" << std::endl;
        }
        else{
            std::cout << "FAILED" << std::endl;
            std::cout << test_cases[i].first << std::endl;
            std::cout << "expected: " << test_cases[i].second << std::endl;
            std::cout << "got: " << test << std::endl;
        }
    }
}