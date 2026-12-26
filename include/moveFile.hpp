#pragma once
#ifndef BRAINY_LUKAS_STRIPAA_MOVEFILE_HPP
#define BRAINY_LUKAS_STRIPAA_MOVEFILE_HPP

#include <filesystem>

int moveFile(std::filesystem::path sourceFile, std::filesystem::path destinationFile); // if destinationFile is a dir, then original filename will be used

int moveFile(std::filesystem::path sourceFile, std::filesystem::path destinationDir, std::string newFilename);

#endif