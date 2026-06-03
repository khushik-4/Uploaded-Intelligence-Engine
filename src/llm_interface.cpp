#include "llm_interface.hpp"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
using json = nlohmann::json;

LLMInterface::LLMInterface(const std::string& endpoint, const std::string& model)
    : endpoint_(endpoint), model_(model) {}

std::string LLMInterface::chat(const std::string& systemPrompt, const std::string& userMessage) {
    json payload = {
        {"model", model_},
        {"messages", json::array({
            {{"role", "system"}, {"content", systemPrompt}},
            {{"role", "user"},   {"content", userMessage}}
        })},
        {"stream", false}
    };

    // Write payload to temp file
    std::ofstream payloadFile("temp_payload.json");
    payloadFile << payload.dump();
    payloadFile.close();

    // Call curl and save response
    std::string cmd = "curl -s -X POST " + endpoint_ +
                      " -H \"Content-Type: application/json\"" +
                      " -d @temp_payload.json > temp_response.json";
    system(cmd.c_str());

    // Read response
    std::ifstream responseFile("temp_response.json");
    if (!responseFile.is_open()) return "[Error: no response file]";

    std::ostringstream ss;
    ss << responseFile.rdbuf();
    std::string response = ss.str();

    try {
        json resp = json::parse(response);
        return resp["message"]["content"].get<std::string>();
    } catch (...) {
        return "[Error: could not parse response]";
    }
}