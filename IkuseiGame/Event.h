#pragma once
#include <string>
#include <vector>

struct EventChoice {
    std::string text;
    int coding;
    int stamina;
    int design;
    int motivation;
    int imagination;
    std::vector<std::string> resultPages;
    std::string flag;
};

struct EventData {
    std::string ID;
    std::string title;
    std::vector<std::string> pages;
    std::vector<EventChoice> choices;
};

struct EventEffect {
    int coding;
    int stamina;
    int design;
    int motivation;
    int creativity;
};

