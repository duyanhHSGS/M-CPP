#pragma once

#include <hypergamy_me_want_chad_registry.hpp>
#include <oofy_doofy_mango_stdio_messenger.hpp>

inline jason make_love_letter_from_oofy_to_scacy() {
    // hopefully the hypergamous foid accepts bro!
    // hahahahahahah! good luck
    std::string_view letter = R"({
    "jsonrpc": "2.0",
    "method" : "initialize",
    "id" : 1,
    "params" : {
        "protocolVersion" : "2025-11-25",
        "capabilities" : {},
        "clientInfo" : {
            "name" : "M-CPP",
            "version" : "1.0"
        }
    }})";
    return jason::parse(letter);
}

inline bool oofy_send_letter(MCP_kid kid, const jason& message) {
    auto wire = message.dump();  // to string as jason line like
    wire += '\n';
    auto sent = send_kid_to_female_android(kid, wire);
    return sent == static_cast<ssize_t>(wire.size());
}

inline jason stacy_receive_letter(MCP_kid kid, std::string& message) {
    auto recieved = receive_female_android(kid, message);
    // if (recieved <= 0) return air;
    if (recieved <= 0) return nullptr;
    auto mango = harvest_mango(message);
    return jason::parse(mango, nullptr, false);
}

inline bool initialize_mcp(MCP_kid kid, std::string& message) {
    auto letter = make_love_letter_from_oofy_to_scacy();
    if (!oofy_send_letter(kid, letter)) return false;
    auto response = stacy_receive_letter(kid, message);
    // fuck! i dont know if she rejects him
    // TODO: do this later
}