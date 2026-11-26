#include <iostream>
#include <fstream>
#include <cstdlib>

int main(int argc, char const *argv[])
{
    if (argc < 2)
    {
        std::cout << "File name to read not provided." << std::endl;
        return 1;
    }

    if (argc > 2)
    {
        std::cout << "Too many arguments provided = only expect one argument." << std::endl;
        return 1;
    }

    std::ifstream infile;
    infile.open(argv[1]);

    if (!infile.is_open())
    {
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    
    std::string word;
    while (infile >> word)
    {
        std::cout << word << ' ';
    }
    
    return 0;
}
