#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

void empty_grid(const std::vector<std::string>& grid, std::vector<std::string>& solution){
    std::string row;
    for(int i = 0; i < grid.size(); i++){
        row.clear();
        for(int j = 0; j < grid[i].size(); j++){
            row.push_back('#');
        }
        solution.push_back(row);
    }
}

void print_row(int row, int rowstart, int rowend, const std::string& word, std::vector<std::string>& solution){
    for(int i = 0; i < solution[0].size(); i++){
        if(rowstart <= i && i <= rowend){
            solution[row][i] = word[i - rowstart];
        }
    }
}

void print_col(int col, int colstart, int colend, const std::string& word, std::vector<std::string>& solution){
    for(int i = 0; i < solution.size(); i++){
        if(colstart <= i && i <= colend){
            solution[i][col] = word[i - colstart];
        }
    }
}

void find_rows(const std::string& word, const std::vector<std::string>& grid, std::vector<std::string>& solution, bool& no_word){
    int k = 0, rowstart, rowend;
    for(int i = 0; i < grid.size(); i++){
        for(int j = 0; j < grid[i].size(); j++){
            while(j + k < grid[i].size() && grid[i][j + k] == word[k]){
                k++;
                if(k == word.size()){
                    rowend = j + word.size() - 1;
                    rowstart = j;
                    print_row(i, rowstart, rowend, word, solution);
                    no_word = false;
                }
            }
            k = 0;
        }
    }
}

void find_cols(const std::string& word, const std::vector<std::string>& grid, std::vector<std::string>& solution, bool& no_word){
    int k = 0, colstart, colend;
    for(int i = 0; i < grid[0].size(); i++){
        for(int j = 0; j < grid.size(); j++){
            while(j + k < grid.size() && grid[j + k][i] == word[k]){
                k++;
                if(k == word.size()){
                    colend = j + word.size() - 1;
                    colstart = j;
                    print_col(i, colstart, colend, word, solution);
                    no_word = false;
                }
            }
            k = 0;
        }
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    empty_grid(grid, solution);
    for(int i = 0; i < words.size(); i++){
        bool no_word = true;
        find_rows(words[i], grid, solution, no_word);
        find_cols(words[i], grid, solution, no_word);
        if(no_word == true){
            not_found.push_back(words[i]);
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





