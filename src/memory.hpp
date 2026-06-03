#pragma once
#include <string>
#include <vector>
#include "json.hpp"
using json = nlohmann::json;

struct MemoryEntry {
    std::string type;
    std::string content;
    std::string timestamp;
};

class MemorySystem {
public:
    MemorySystem(const std::string& filepath);
    void addMemory(const std::string& type, const std::string& content);
    std::vector<MemoryEntry> getAllMemories() const;
    std::vector<MemoryEntry> getMemoriesByType(const std::string& type) const;
    std::string summarizeForPrompt() const;
    void save();
    void load();
private:
    std::string filepath_;
    std::vector<MemoryEntry> memories_;
};