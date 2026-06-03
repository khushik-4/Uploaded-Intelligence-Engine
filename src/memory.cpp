#include "memory.hpp"
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>

MemorySystem::MemorySystem(const std::string& filepath) : filepath_(filepath) {
    load();
}

std::string currentTimestamp() {
    time_t now = time(0);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", localtime(&now));
    return std::string(buf);
}

void MemorySystem::addMemory(const std::string& type, const std::string& content) {
    MemoryEntry entry;
    entry.type = type;
    entry.content = content;
    entry.timestamp = currentTimestamp();
    memories_.push_back(entry);
    save();
    std::cout << "[Memory saved: " << type << "]\n";
}

std::vector<MemoryEntry> MemorySystem::getAllMemories() const {
    return memories_;
}

std::vector<MemoryEntry> MemorySystem::getMemoriesByType(const std::string& type) const {
    std::vector<MemoryEntry> result;
    for (const auto& m : memories_) {
        if (m.type == type) result.push_back(m);
    }
    return result;
}

std::string MemorySystem::summarizeForPrompt() const {
    std::ostringstream oss;
    oss << "=== User Memory Bank ===\n";
    for (const auto& m : memories_) {
        oss << "[" << m.type << "] " << m.content << "\n";
    }
    return oss.str();
}

void MemorySystem::save() {
    json j = json::array();
    for (const auto& m : memories_) {
        j.push_back({ {"type", m.type}, {"content", m.content}, {"timestamp", m.timestamp} });
    }
    std::ofstream f(filepath_);
    f << j.dump(2);
}

void MemorySystem::load() {
    std::ifstream f(filepath_);
    if (!f.is_open()) return;
    json j;
    f >> j;
    for (const auto& item : j) {
        MemoryEntry e;
        e.type = item["type"];
        e.content = item["content"];
        e.timestamp = item["timestamp"];
        memories_.push_back(e);
    }
}