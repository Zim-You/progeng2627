#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>

// reading from text files using a loop and printing the sum

int main(){
    std::ifstream infile; 
    infile.open("input.txt");

    if(infile.is_open()){ 
        int tmp, sum=0;

        while(infile >> tmp){
            sum += tmp;
        }
        std::cout << "the sum is: " << sum << std::endl;
        infile.close(); 

    }
    else{
        std::cout << "error opening file" << std::endl;
    }
}

///testing using an early return when the file can't be opened & customized filename input

int main(){
    std::ifstream infile;
    std::string name; 
    std::cout << "please enter the file name: " << std::endl;
    std::cin >> name;
    infile.open(name);

    if(!infile.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    int tmp;

    while(infile >> tmp){
        std::cout << tmp << std::endl;
    }

    infile.close();
}

// Print the content of a text file in reversed order

int main(){
    std::ifstream infile; 
    infile.open("input.txt");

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
    for (int i=v.size()-1; i>-1; i--){
        std::cout << v[i] << std::endl;
    }
}

// Reading from text files using a loop

int main(){
    std::ifstream infile; 
    infile.open("input.txt");

    std::vector<std::string> v;

    if(!infile.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    std::string tmp;

    while(infile >> tmp){
        v.push_back(tmp); 
    }

    infile.close();
    for (int i=v.size()-1; i>-1; i--){
        std::cout << v[i] << std::endl;
    }
}