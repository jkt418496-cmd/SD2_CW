#pragma once
#include <string>

class VolumeManager {
public:
    void displayBooks(const std::string& filename);
    void displayBooksByRating(const std::string& filename, float minRating);
    void deleteBookById(const std::string& filename, const std::string& bookId);
};
