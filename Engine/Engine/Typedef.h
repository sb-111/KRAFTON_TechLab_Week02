#pragma once
#include <vector>
#include <string>
#include <unordered_map>
typedef unsigned int uint32;

typedef int int32;

template<typename T>
using TArray = std::vector<T>;

using FString = std::string;

template<typename K, typename T>
using TMap = std::unordered_map<K,T>;
 