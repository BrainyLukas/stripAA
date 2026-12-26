#include <iostream>
#include <vector>
#include <limits>
#include <filesystem>

#include "../include/operation.hpp"
#include "../include/moveFile.hpp"

namespace fs = std::filesystem;

int main()
{
    // SRC
    std::string SRC = "input";

    verifySRC:
    if (fs::exists(SRC) && fs::is_directory(SRC))
        goto next;
    
    std::cerr << "Cannot find directory SRC = " << SRC << std::endl;
    std::cout << "Do you want to set another location? (y/n): ";
    if (char c; (std::cin >> c) && c == 'y')
        goto newPathSRC;
    return 1;

    newPathSRC:
    std::cout << "Set new SRC, don't include ' \" ' nor '/' at the end, SRC = ";
    std::getline(std::cin >> std::ws, SRC);
    goto verifySRC;

    next:

    // OUTPUT
    std::string OUTPUT = "output";

    verifyOUTPUT:
    if (fs::exists(OUTPUT) && fs::is_directory(OUTPUT))
        goto main;
    
    std::cerr << "Cannot find directory OUTPUT = " << OUTPUT << std::endl;
    std::cout << "Do you want to set another location? (y/n): ";
    if (char c; (std::cin >> c) && c == 'y')
        goto newPathOUTPUT;
    return 1;

    newPathOUTPUT:
    std::cout << "Set new OUTPUT, don't include ' \" ' nor '/' at the end, OUTPUT = ";
    std::getline(std::cin >> std::ws, OUTPUT);
    goto verifyOUTPUT;

    main:

    FILEs removedFiles;

    std::cout << "Started Stripping process.." << std::endl;

    std::cout << "\nRemoving all files which are not needed.." << std::endl <<
                 "--------------------------------------------------" << std::endl;
    look(Operation::remove | Operation::startsWith, ".", SRC, OUTPUT, removedFiles);

    std::cout << "\nSaving known goood files.." << std::endl <<
                 "--------------------------------------------------" << std::endl;
    look(Operation::save | Operation::contains, "README", SRC, OUTPUT, removedFiles);

    std::string relPathSpacing = "";
    for (int i = 0; i < removedFiles.largestFileRelPathLength; i++)
        relPathSpacing += ' ';
    std::string filenameSpacing = "";
    for (int i = 0; i < removedFiles.largestFileFilenameLength; i++)
        filenameSpacing += ' ';

    std::cout << "\nREMOVED FILES: " << std::endl <<
                 "--------------------------------------------------" << std::endl;
    for (const auto& entry : removedFiles.files)
    {
        std::cout << " | " << entry[0] << relPathSpacing.substr(0, removedFiles.largestFileRelPathLength - entry[0].length()) << " | " << entry[1] << filenameSpacing.substr(0, removedFiles.largestFileFilenameLength - entry[1].length()) << " | " << std::endl;
    }

    std::cin.get();
    return 0;
}