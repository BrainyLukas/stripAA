#pragma once
#ifndef BRAINY_LUKAS_STRIPAA_OPERATION_HPP
#define BRAINY_LUKAS_STRIPAA_OPERATION_HPP

#include <type_traits>
#include <vector>
#include <string>

enum class Operation
{
    none = 0,

    nameOnly = 1,
    extensionOnly = 2,

    wholeFilename = 3, // explicit way of telling program to check both name and extension, but it implicitly does it except when you set nameOnly or extensionOnly

    remove = 4,
    save = 8,

    skip = 12,

    equals = 64,
    contains = 128,
    startsWith = 256,
    endsWith = 512,

    recurse = 4096
};

inline constexpr Operation operator|(Operation lhs, Operation rhs)
{
    using T = std::underlying_type_t<Operation>;
    return static_cast<Operation>(static_cast<T>(lhs) | static_cast<T>(rhs));
}

inline constexpr Operation operator&(Operation lhs, Operation rhs)
{
    using T = std::underlying_type_t<Operation>;
    return static_cast<Operation>(static_cast<T>(lhs) & static_cast<T>(rhs));
}

inline constexpr Operation& operator|=(Operation& lhs, Operation rhs)
{
    lhs = lhs | rhs;
    return lhs;
}

inline constexpr Operation& operator&=(Operation& lhs, Operation rhs)
{
    lhs = lhs & rhs;
    return lhs;
}

inline constexpr bool hasOperation(Operation value, Operation flag) noexcept
{
    using Underlying = std::underlying_type_t<Operation>;
    const auto v = static_cast<Underlying>(value);
    const auto f = static_cast<Underlying>(flag);

    if (flag == Operation::remove || flag == Operation::save) {
        constexpr auto skipMask = static_cast<Underlying>(Operation::skip);
        if ((v & skipMask) == skipMask) {
            return false;
        }
    }

    if (f == 0) {
        return v == 0;
    }

    return (v & f) == f;
}

bool testLookQuery(const Operation& queryOp, const std::string queryData, std::string item);

struct FILEs
{
    std::vector<std::vector<std::string>> files;
    int largestFileRelPathLength = 0;
    int largestFileFilenameLength = 0;
};


void look(const Operation& queryOps, const std::string& queryData, const std::filesystem::path& srcRoot, const std::filesystem::path& outputRoot, FILEs& removedFiles, std::filesystem::path relPath = "");

#endif