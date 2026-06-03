#pragma once
#include "memory.hpp"
#include <string>

struct PersonalityProfile {
    std::string tone;
    std::string writingStyle;
    std::string coreValues;
    std::string commonPhrases;
};

class PersonalityEngine {
public:
    PersonalityEngine(MemorySystem& memory);
    PersonalityProfile buildProfile() const;
    std::string generateSystemPrompt() const;
private:
    MemorySystem& memory_;
};