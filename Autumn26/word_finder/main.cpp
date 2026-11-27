#include <iostream>
#include <vector>
#include <string>

bool is_line_all_hashtags(const std::string& line)
{
    for (int i = 0; i < line.size(); i++)
    {
        if (line[i] != '#')
        {
            return false;
        }
    }
    return true;
}

std::string hashtag_line(int n)
{
    std::string hashtag_line;
    for (int i = 0; i < n; i++)
    {
        hashtag_line += '#';
    }
    return hashtag_line;
}

// This function takes a line input and a word input
// It will return the line with '#' everywhere there is not a word and keep the word elsewhere
// For example, in the line "xappleg" if it wanted to find the word "apple", it will return "#apple#"
std::string find_word_in_line(const std::string& line, const std::string& word)
{
    // This window basically acts as a queue
    std::string window = hashtag_line(word.size());
    std::string output_line = hashtag_line(line.size());
    
    for (int word_end_position = 0; word_end_position < line.size(); word_end_position++)
    {
        // This is removing the first character, and appending the new character back onto the window
        window = window.substr(1) + line[word_end_position];

        if (window == word)
        {
            int word_start_position = word_end_position - (word.size() - 1);
            output_line = output_line.substr(0, word_start_position)            + 
                          word                                                  + 
                          output_line.substr(word_end_position + 1);
            return output_line;
        }
    }

    return output_line;
}

std::string merge_two_lines(const std::string& line1, const std::string& line2)
{
    std::string merged_line;
    for (int i = 0; i < line1.size(); i++)
    {
        if (line1[i] != '#')
        {
            merged_line.push_back(line1[i]);
        }
        else if (line2[i] != '#')
        {
            merged_line.push_back(line2[i]);
        }
        else
        {
            merged_line.push_back('#');
        }
    }
    return merged_line;
}

void get_not_found_words
(
    const std::vector<std::string>& words, 
    const std::vector<std::string>& found_words,
    std::vector<std::string>& not_found
)
{
    for (int i = 0; i < words.size(); i++)
    {
        bool word_found = false;
        for (int j = 0; j < found_words.size(); j++)
        {
            if (words[i] == found_words[j])
            {
                word_found = true;
            }
        }
        
        if (!word_found)
        {
            not_found.push_back(words[i]);
        }
    }
}

void find_words_in_grid
(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) 
{
    std::vector<std::string> found_words;

    for (int i = 0; i < grid.size(); i++)
    {
        std::string line = grid[i];
        std::string solved_line = hashtag_line(line.size());

        for (int j = 0; j < words.size(); j++)
        {
            std::string word = words[j];
            std::string found_line = find_word_in_line(line, word);
            
            if (!is_line_all_hashtags(found_line))
            {
                found_words.push_back(word);
                solved_line = merge_two_lines(solved_line, found_line);
            }
        }

        solution.push_back(solved_line);
    }

    get_not_found_words(words, found_words, not_found);
}

void merge_grids
(
    const std::vector<std::string>& grid1,
    const std::vector<std::string>& grid2,
    std::vector<std::string>& merged_grid
)
{
    for (int i = 0; i < grid1.size(); i++)
    {
        merged_grid.push_back(merge_two_lines(grid1[i], grid2[i]));
    }
}

void transpose_grid
(
    const std::vector<std::string>& grid,
    std::vector<std::string>& transposed_grid
)
{
    for (int i = 0; i < grid[0].size(); i++)
    {
        std::string transposed_line = "";
        for (int j = 0; j < grid.size(); j++)
        {
            transposed_line += grid[j][i];
        }
        
        transposed_grid.push_back(transposed_line);
    }
}

void intersection
(
    const std::vector<std::string>& v1, 
    const std::vector<std::string>& v2, 
    std::vector<std::string>& intersection
)
{
    for (int i = 0; i < v1.size(); i++)
    {
        bool duplicate = false;
        for (int j = 0; j < v2.size(); j++)
        {
            if (v1[i] == v2[j])
            {
                duplicate = true;
            }
        }
        
        if (duplicate)
        {
            intersection.push_back(v1[i]);
        }
    }
}

void find_words
(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{
    // Find horizontal words
    std::vector<std::string> horizontal_solution;
    std::vector<std::string> horizontal_not_found;
    find_words_in_grid(grid, words, horizontal_solution, horizontal_not_found);

    // Find vertical words
    std::vector<std::string> transposed_grid;
    transpose_grid(grid, transposed_grid);
    std::vector<std::string> transposed_vertical_solution;
    std::vector<std::string> vertical_not_found;
    find_words_in_grid(transposed_grid, words, transposed_vertical_solution, vertical_not_found);
    std::vector<std::string> vertical_solution;
    transpose_grid(transposed_vertical_solution, vertical_solution);

    // Merge grids
    merge_grids(horizontal_solution, vertical_solution, solution);

    // Find intersection of two not_founds
    intersection(horizontal_not_found, vertical_not_found, not_found);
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