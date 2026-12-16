#pragma once

#include "BSMemoryUtils.hpp"

#include <vector>
#include <map>
#include <unordered_map>

template<class T>
using BSScrapVector = std::vector<T, BSScrapAllocator<T>>;

template<class KEY, class DATA, class LESS = std::less<KEY>>
using BSScrapMap = std::map<KEY, DATA, LESS, BSScrapAllocator<std::pair<const KEY, DATA>>>;

template<class KEY, class DATA, class HASHER = std::hash<KEY>, class EQUAL = std::equal_to<KEY>>
using BSScrapUnorderedMap = std::unordered_map<KEY, DATA, HASHER, EQUAL, BSScrapAllocator<std::pair<const KEY, DATA>>>;