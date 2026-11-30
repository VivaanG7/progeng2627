#include <iostream>
#include <vector>
#include <string>


void make_blank(const std::vector<std::string>& grid, std::vector<std::string>& blank) {
    blank.clear();
    for (int i = 0; i < grid.size(); i++) {
        std::string row;
        for (int j = 0; j < grid[0].size(); j++) {
            row.push_back('#');
        }
        blank.push_back(row);
    }
}

bool fits_across(const std::vector<std::string>& grid, const std::string& word, int r, int c) {
    int num_cols = grid[0].size();

    if (c + word.size() > num_cols) {          
        return false;
    }

    for (int k = 0; k < word.size(); k++) {    
        if (grid[r][c + k] != word[k]) {       
            return false;
        }
    }

    return true;                           
}

bool fits_down(const std::vector<std::string>& grid, const std::string& word, int r, int c) {
    int num_rows = grid.size();

    if (r + word.size() > num_rows) {          
        return false;
    }

    for (int k = 0; k < word.size(); k++) {    
        if (grid[r + k][c] != word[k]) {       
            return false;
        }
    }

    return true;                               
}

void copy_across(std::vector<std::string>& solution, const std::string& word, int r, int c) {
    for (int k = 0; k < word.size(); k++) {
        solution[r][c + k] = word[k];
    }
}

void copy_down(std::vector<std::string>& solution, const std::string& word, int r, int c) {
    for (int k = 0; k < word.size(); k++) {
        solution[r + k][c] = word[k];
    }
}
// ---------- required function (signature must not change) ----------

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{

    make_blank(grid, solution);   // for now: only builds the # grid
    not_found.clear();


    for (int i = 0; i < words.size(); i++) {
        bool found = false;

        for (int r = 0; r < grid.size(); r++) {
            for (int c = 0; c < grid[0].size(); c++) {
                if (fits_across(grid, words[i], r, c)) {
                    copy_across(solution, words[i], r, c);
                    found = true;
                }
                if (fits_down(grid, words[i], r, c)) {
                    copy_down(solution, words[i], r, c);
                    found = true;
                }
            }
        }

        if (!found) {
            not_found.push_back(words[i]);
        }
    }    
}


int main() {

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

    if ((solution == expected_solution) && (not_found == expected_not_found)) {
        std::cout << "test passed" << std::endl;
    }
    else {
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for (int i = 0; i < solution.size(); i++) {
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for (int i = 0; i < not_found.size(); i++) {
        std::cout << not_found[i] << std::endl;
    }
}