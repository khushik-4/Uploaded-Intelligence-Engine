#include <iostream>
#include <string>
#include <filesystem>
#include "memory.hpp"
#include "personality.hpp"
#include "llm_interface.hpp"

void printBanner() {
    std::cout << "\n";
    std::cout << "  =============================================\n";
    std::cout << "  |    UPLOADED INTELLIGENCE ENGINE  v1.0   |\n";
    std::cout << "  |   Your Digital Twin Awaits              |\n";
    std::cout << "  =============================================\n";
    std::cout << "\n";
}

void printHelp() {
    std::cout << "\n--- COMMANDS ---\n";
    std::cout << "/upload personality <text>  - Upload personality trait\n";
    std::cout << "/upload preference <text>   - Upload a preference\n";
    std::cout << "/upload memory <text>       - Upload a memory or event\n";
    std::cout << "/upload message <text>      - Upload a message sample\n";
    std::cout << "/memories                   - View all stored memories\n";
    std::cout << "/profile                    - View personality profile\n";
    std::cout << "/talk <message>             - Talk to your digital twin\n";
    std::cout << "/help                       - Show this menu\n";
    std::cout << "/quit                       - Exit\n";
    std::cout << "----------------\n\n";
}

int main() {
    printBanner();

    std::filesystem::create_directories("data");

    MemorySystem memory("data/memory.json");
    PersonalityEngine personality(memory);
    LLMInterface llm("http://localhost:11434/api/chat", "llama3");

    std::cout << "Welcome to your Uploaded Intelligence Engine.\n";
    std::cout << "Type /help to see commands.\n\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        if (line == "/quit") {
            std::cout << "Goodbye. Your intelligence persists.\n";
            break;
        }
        else if (line == "/help") {
            printHelp();
        }
        else if (line == "/memories") {
            auto all = memory.getAllMemories();
            if (all.empty()) { std::cout << "No memories stored yet.\n"; }
            else {
                std::cout << "\n--- MEMORY BANK (" << all.size() << " entries) ---\n";
                for (const auto& m : all)
                    std::cout << "[" << m.timestamp << "] [" << m.type << "] " << m.content << "\n";
                std::cout << "---\n\n";
            }
        }
        else if (line == "/profile") {
            std::cout << "\n--- SYSTEM PROMPT PREVIEW ---\n";
            std::cout << personality.generateSystemPrompt() << "\n---\n\n";
        }
        else if (line.rfind("/upload ", 0) == 0) {
            std::string rest = line.substr(8);
            size_t space = rest.find(' ');
            if (space == std::string::npos) {
                std::cout << "Usage: /upload <type> <content>\n";
            } else {
                std::string type = rest.substr(0, space);
                std::string content = rest.substr(space + 1);
                memory.addMemory(type, content);
                std::cout << "Uploaded: [" << type << "] " << content << "\n\n";
            }
        }
        else if (line.rfind("/talk ", 0) == 0) {
            std::string userMsg = line.substr(6);
            std::cout << "\n[Digital Twin thinking...]\n";
            std::string sysPrompt = personality.generateSystemPrompt();
            std::string reply = llm.chat(sysPrompt, userMsg);
            std::cout << "\n[Digital Twin]: " << reply << "\n\n";
        }
        else {
            std::cout << "Unknown command. Type /help to see all commands.\n";
        }
    }
    return 0;
}