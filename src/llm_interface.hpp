#pragma once
#include <string>

class LLMInterface {
public:
    LLMInterface(const std::string& endpoint, const std::string& model);
    std::string chat(const std::string& systemPrompt, const std::string& userMessage);
private:
    std::string endpoint_;
    std::string model_;
};