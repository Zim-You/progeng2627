#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>

// read the content of a text file and print it on another file in reversed order

int main(){
    std::string inputfilename;
    std::cout << "enter name of input file: " << std::endl;
    std::cin >> inputfilename;

    std::ifstream infile; 
    infile.open(inputfilename);


    std::vector<int> v;

    if(!infile.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp;

    while(infile >> tmp){
        v.push_back(tmp); 
    }
    infile.close(); 
    
    std::ofstream outfile;
    outfile.open("output.txt");
    if (!outfile.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    for (int i=v.size()-1; i>-1; i--){
        outfile << v[i] << std::endl;
    }
    outfile.close();
}


// fruit sets

int search_vector(std::string s, const std::vector<std::string>& vin){
    for (int i=0; i<vin.size(); i++){
        if (s == vin[i]){
            return i;            
        }
    }
    return -1;
}


void union_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){   
    vout = vin1;
    for (int i=0; i<vin2.size(); i++){
        if (search_vector(vin2[i],vout) == -1){
            vout.push_back(vin2[i]);
        }
    }
}

void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for (int i=0; i<vin1.size(); i++){
        if (search_vector(vin1[i],vin2) != -1){
            vout.push_back(vin1[i]);
        }
    }   
}

int main(){

    std::ifstream infile1;
    std::ifstream infile2;

    std::string name1;
    std::string name2;

    std::string tmp;

    std::vector<std::string> vin1;
    std::vector<std::string> vin2;

    std::cout << "enter name of the first input file: " << std::endl;
    std::cin >> name1;
    infile1.open(name1);

    std::cout << "enter name of the second input file: " << std::endl;
    std::cin >> name2;
    infile2.open(name2);

    if(!infile1.is_open() || !infile2.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    while (infile1 >> tmp){
        vin1.push_back(tmp);
    }
    while (infile2 >> tmp){
        vin2.push_back(tmp);
    }

    std::ofstream outfile1;
    std::ofstream outfile2;

    std::vector<std::string> vout1;
    std::vector<std::string> vout2;

    outfile1.open("union.txt");
    outfile2.open("intersection.txt");
    union_vector(vin1, vin2, vout1);
    intersection_vector(vin1, vin2, vout2);
    for (int i=0; i<vout1.size(); i++){
        outfile1 << vout1[i] << std::endl;
    }
    for (int i=0; i<vout2.size(); i++){
        outfile2 << vout2[i] << std::endl;
    }
    infile1.close();
    infile2.close();
    outfile1.close();
    outfile2.close();
}