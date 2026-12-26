#include <iostream>
#include "../include/moveFile.hpp"
#include "../include/operation.hpp"

namespace fs = std::filesystem;

int moveFile (fs::path sourceFile, fs::path destinationFile)
{
    if (fs::is_directory(destinationFile))
        destinationFile /= sourceFile.filename();

    std::error_code ec;

    if (ec) 
    {
        if (destinationFile.has_parent_path())
            fs::create_directories(destinationFile.parent_path());

        fs::copy(sourceFile, destinationFile, fs::copy_options::overwrite_existing, ec);
        if (!ec) {
            //fs::remove_all(sourceFile, ec);
        }
    }

    return ec.value();
}

int moveFile(fs::path sourceFile, fs::path destinationDir, std::string newFilename)
{
    return moveFile(sourceFile, destinationDir / newFilename);
}

bool testLookQuery(const Operation& queryOp, const std::string queryData, std::string item)
{
    if (queryOp == Operation::equals)
        return (item == queryData);
    else if (queryOp == Operation::contains)
        return (item.find(queryData) != std::string::npos);

    else if(queryOp == Operation::startsWith)
        return (item.rfind(queryData, 0) == 0); 
    else if (queryOp == Operation::endsWith)
        return (item.rfind(queryData, item.length()-queryData.length()) == item.length()-queryData.length());

    else return false;
}

void look(const Operation& queryOps, const std::string& queryData, const fs::path& srcRoot, const fs::path& outputRoot, FILEs& removedFiles, fs::path relPath)
{
    if (hasOperation(queryOps, Operation::skip))
        return;

    if (!(hasOperation(queryOps, Operation::save) || hasOperation(queryOps, Operation::remove)))
        return;

    for (const auto& entry : fs::directory_iterator(srcRoot / relPath))
    {
        if (entry.is_directory())
        {
            if (hasOperation(queryOps, Operation::recurse))
                look(queryOps, queryData, srcRoot, outputRoot, removedFiles, relPath / entry.path().filename());

            continue;
        }

        bool match = false;

        std::string search = entry.path().filename().string();
        if (!hasOperation(queryOps, Operation::wholeFilename))
        {
            if (hasOperation(queryOps, Operation::nameOnly))
                search = entry.path().filename().stem().string();
            else if (hasOperation(queryOps, Operation::extensionOnly))
                search = entry.path().filename().extension().string();
        }

        if (hasOperation(queryOps, Operation::equals))
            match = testLookQuery(Operation::equals, queryData, search);
        else if (hasOperation(queryOps, Operation::contains))
            match = testLookQuery(Operation::contains, queryData, search);
        else if (hasOperation(queryOps, Operation::startsWith))
            match = testLookQuery(Operation::startsWith, queryData, search);
        else if (hasOperation(queryOps, Operation::endsWith))
            match = testLookQuery(Operation::endsWith, queryData, search);

        if (match)
        {
            std::string relPath = fs::relative(entry.path().parent_path(), srcRoot).string() + '/';
            std::string filename = entry.path().filename().string();

            if (hasOperation(queryOps, Operation::save))
            {
                std::cout << "$s > rel path: " << relPath << " > file: " << filename << std::endl <<
                             "  \\- moved file, code = " << moveFile(entry.path(), outputRoot / "save") << std::endl;
            }
            else
            {

                if (relPath.length() > removedFiles.largestFileRelPathLength)
                    removedFiles.largestFileRelPathLength = relPath.length();
                if (filename.length() > removedFiles.largestFileFilenameLength)
                    removedFiles.largestFileFilenameLength = filename.length();

                std::cout << "$r > rel path: " << relPath << " > file: " << filename << std::endl <<
                             "  \\- moved file, code = " << moveFile(entry.path(), outputRoot / "remove") << std::endl;

                removedFiles.files.push_back({relPath, filename});
            }
        }
    }
}