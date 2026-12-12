#ifndef MIPT_CPP_REPOSITORY_H
#define MIPT_CPP_REPOSITORY_H

#include <stdexcept>
#include <utility>
#include <vector>

template <class T>
requires requires(const T& item) {{ item.id } -> std::same_as<const int&>;}
class Repository {
    std::vector<T> items;
public:
    explicit Repository(std::vector<T>&& items_) {
        items = std::move(items_);
    }

    const std::vector<T>& getItems() const {
        return items;
    }

    void add(T item) {
        items.push_back(std::move(item));
    }

    const T& get(const int id) const {
        return items[indexOf(id)];
    }

    void replace(T item) {
        const auto index = indexOf(item.id);
        items[index] = std::move(item);
    }

    void remove(const int id) {
        const auto index = indexOf(id);
        items.erase(items.begin() + index);
    }

private:
    [[nodiscard]] std::size_t indexOf(int id) const {
        for (std::size_t index = 0; index < items.size(); ++index) {
            if (items[index].id == id) {
                return index;
            }
        }
        throw std::out_of_range("Event ID not found.");
    }
};

#endif  // MIPT_CPP_REPOSITORY_H
