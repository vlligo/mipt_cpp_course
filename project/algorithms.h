#ifndef MIPT_CPP_ALGORITHMS_H
#define MIPT_CPP_ALGORITHMS_H

#include <algorithm>
#include <vector>

template <typename T, typename Checker>
std::vector<T> selectItems(const std::vector<T>& items, Checker checker) {
    std::vector<T> selected;
    for (const auto& item : items ) {
        if (checker(item)) {
            selected.push_back(item);
        }
    }
    return selected;
}

template <typename T, typename Key>
void sortItemsBy(std::vector<T>& items, Key keyFunction) {
    std::sort(items.begin(), items.end(), [&keyFunction](const T& left, const T& right) {
        return keyFunction(left) < keyFunction(right);
    });
}

#endif  // MIPT_CPP_ALGORITHMS_H
