#include <iostream>
#include <vector>
#include <string>

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) 
{
    int row_count = grid.size();
    int column_count = grid[0].size();

//initialising the solution to all '#'
    for (int row_index = 0; row_index < row_count; row_index++) {
            solution.push_back(std::string(column_count, '#'));
    }

    for (int word_index = 0; word_index < words.size(); word_index++) {
        bool word_found = false;

        for (int row_index = 0; row_index < row_count; row_index++) {
            for (int column_index = 0; column_index < column_count; column_index++) {

                //compare the first letter of each word with each letter in the grid horizontally
                if (words[word_index][0] == grid[row_index][column_index]) {

                    //search in two directions: horizontal & vertical

                    for (int direction = 0; direction < 2; direction++) {
                        int row_step = 0;
                        int column_step = 0;

                        if (direction == 0) { //horizontal search (from left to right)
                            column_step = 1;
                        }
                        else {
                            row_step = 1; //vertical search (from top to bottom)
                        }

                        int character_index = 1; //start from the second letter (index=1) of the word
                        bool mismatch = false;

                        while (character_index < words[word_index].size() && mismatch == false) {

                            //if horizontal search: column_step=1, row_step=0, checked_row=row_index (check in the same row), checked_column +1 each time
                            int checked_row = row_index + row_step * character_index;
                            int checked_column = column_index + column_step * character_index;

                            if (checked_row >= row_count || checked_column >= column_count) {
                                mismatch = true; //out of range
                            }
                            else if (words[word_index][character_index] != grid[checked_row][checked_column]) {
                                mismatch = true;
                            }

                            character_index++;
                        }

                        if (mismatch == false) {
                            word_found = true;

                            //when the word is found, "write" it into solution in corresponding position

                            for (int character_index = 0; character_index < words[word_index].size(); character_index++) {

                                //same indexing method used as when searching the word in the grid
                                int solution_row = row_index + row_step * character_index;
                                int solution_column = column_index + column_step * character_index;

                                solution[solution_row][solution_column] = words[word_index][character_index];
                            }
                        }
                    }
                }
            }
        }

        //push the words that are not found into vector not_found
        if (word_found == false) {
            not_found.push_back(words[word_index]);
        }
    }
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}