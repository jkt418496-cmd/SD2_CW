#pragma once
#include <string>

class RatingManager {
public:
    void submitRating(const std::string& userId, const std::string& bookId, float rating);
};
