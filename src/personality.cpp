#include "personality.hpp"
#include <sstream>

PersonalityEngine::PersonalityEngine(MemorySystem& memory) : memory_(memory) {}

PersonalityProfile PersonalityEngine::buildProfile() const {
    PersonalityProfile profile;
    auto personality = memory_.getMemoriesByType("personality");
    auto preferences = memory_.getMemoriesByType("preference");

    std::ostringstream toneStream, valuesStream;

    for (const auto& m : personality) {
        toneStream << m.content << " ";
    }
    for (const auto& m : preferences) {
        valuesStream << m.content << " ";
    }

    profile.tone = toneStream.str();
    profile.coreValues = valuesStream.str();
    profile.writingStyle = "As described by the user.";
    profile.commonPhrases = "Patterns learned from uploaded messages.";
    return profile;
}

std::string PersonalityEngine::generateSystemPrompt() const {
    PersonalityProfile p = buildProfile();
    std::string memoryContext = memory_.summarizeForPrompt();

    std::ostringstream prompt;
    prompt << "You are the digital twin of the user.\n";
    prompt << "You think, speak, and reason EXACTLY as they do.\n";
    prompt << "You have access to their memory bank below.\n\n";
    prompt << memoryContext << "\n";
    prompt << "Personality traits: " << p.tone << "\n";
    prompt << "Core values: " << p.coreValues << "\n";
    prompt << "When the user talks to you, respond as their digital twin.\n";
    prompt << "Match their tone. Use their vocabulary. Think like them.\n";
    return prompt.str();
}