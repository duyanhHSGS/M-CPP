#pragma once

#include <hypergamy_me_want_chad_registry.hpp>
#include <oofy_doofy_mango_stdio_messenger.hpp>
#include <utility>
#include <vector>

struct MCP_server {
    std::string name;
    MCP_kid kid;
    std::string chad = "";
    jason gears = nullptr;
};

inline std::vector<MCP_server> servers;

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

inline bool oofy_send_letter(MCP_kid& kid, const jason& message) {
    auto wire = message.dump();  // to string as jason line like
    wire += '\n';
    auto sent = send_kid_to_female_android(kid, wire);
    return sent == static_cast<ssize_t>(wire.size());
}

inline jason stacy_receive_letter(MCP_kid& kid, std::string& message) {
    auto recieved = receive_female_android(kid, message);
    // if (recieved <= 0) return air;
    if (recieved <= 0) return nullptr;
    auto mango = harvest_mango(message);
    return jason::parse(mango, nullptr, false);
}

inline bool check_the_letter_if_its_ltn(const jason& message, uint64_t id) {
    // general generic genetic mcp response
    if (!message.is_object() || !message.contains("id")) return false;
    if (!(message["id"] == id)) return false;
    if (!message.contains("result") || !message.at("result").is_object()) return false;
    if (!message.contains("jsonrpc") || message.at("jsonrpc") != "2.0") return false;
    if (message.contains("error")) return false;
    return true;
}

inline bool initialize_mcp(MCP_kid& kid, std::string& message) {
    auto letter = make_love_letter_from_oofy_to_scacy();
    letter["id"] = kid.next_id++;
    if (!oofy_send_letter(kid, letter)) return false;
    auto response = stacy_receive_letter(kid, message);

    // the reply will look like this bs
    //{
    //     "jsonrpc": "2.0",
    //     "id": 1,
    //     "result": {
    //         "protocolVersion": "2025-11-25",
    //         "capabilities": {
    //             "tools": {}
    //         },
    //         "serverInfo": {
    //             "name": "TestServer",
    //             "version": "1.0"
    //         }
    //     }
    // }

    // validation logic fuck i have to use my iq, i hate using a brain
    if (!check_the_letter_if_its_ltn(response, letter["id"].get<uint64_t>())) return false;

    const auto& result = response["result"];
    // must look like this
    // {
    // "protocolVersion": "2025-11-25",
    // "capabilities": {
    //     "tools": {}
    // },
    // "serverInfo": {
    //     "name": "TestServer",
    //     "version": "1.0"
    // }
    if (!result.contains("protocolVersion") || result.at("protocolVersion") != "2025-11-25") return false;
    if (!result.contains("capabilities") || !result.at("capabilities").is_object()) return false;
    if (!result.contains("serverInfo") || !result.at("serverInfo").is_object()) return false;
    // thats validation, long and exhausting and its not even done
    // TODO: do it
    // hmm, it should counts as stacy accepting oofy
    // hooray! oofy was settled down
    // he can live happily ever after
    // hopefully not get cheated on
    // wedding time?

    const jason wedding = {
        {"jsonrpc", "2.0"},
        {"method", "notifications/initialized"}};
    return oofy_send_letter(kid, wedding);
}

inline jason check_fridge_for_gears(MCP_kid& kid, std::string& fridge) {
    const auto id = kid.next_id++;
    const jason fridge_opening = {
        {"jsonrpc", "2.0"},
        {"id", id},
        {"method", "tools/list"}};
    if (!oofy_send_letter(kid, fridge_opening)) return nullptr;
    auto response = stacy_receive_letter(kid, fridge);
    // fucking validate again... i hate this!
    if (!check_the_letter_if_its_ltn(response, id)) return nullptr;
    // parsing shits
    // return response;
    const auto& result = response["result"];

    if (!result.contains("tools") || !result["tools"].is_array())
        return nullptr;

    return result["tools"];
    // comprenehsive of a tool example:
    // {
    // "name": "harvest_mango",
    // "title": "Mango Harvester",
    // "description": "Harvest mangoes from the garden",
    // "inputSchema": {
    //     "type": "object",
    //     "properties": {
    //         "amount": {
    //             "type": "integer",
    //             "minimum": 1,
    //             "maximum": 100
    //         },
    //         "ripe_only": {
    //             "type": "boolean",
    //             "default": true
    //         }
    //     },
    //     "required": ["amount"],
    //     "additionalProperties": false
    // },
    // "outputSchema": {
    //     "type": "object",
    //     "properties": {
    //         "harvested": {
    //             "type": "integer"
    //         }
    //     },
    //     "required": ["harvested"]
    // },
    // "annotations": {
    //     "readOnlyHint": false,
    //     "destructiveHint": false,
    //     "idempotentHint": false,
    //     "openWorldHint": false
    // },
    // "execution": {
    //     "taskSupport": "forbidden"
    // }}

    // the code should just fucking
    // return response["result"]["tools"];
    // but life is hard man.
}

inline bool welcome_to_bp_brother(std::string name, const char* path, auto... args) {
    MCP_server bro{name, spawn_holy_genetic_kid(path, args...)};

    if (bro.kid.pid <= 0) return false;
    if (!initialize_mcp(bro.kid, bro.chad)) {
        ground_kid(bro.kid);
        return false;
    }

    if ((bro.gears = check_fridge_for_gears(bro.kid, bro.chad)).is_null()) {
        ground_kid(bro.kid);
        return false;
    }  // holy wrap iq, it should be an array, alr checked.
    servers.push_back(std::move(bro));
    return true;
}

inline jason pack_gears_together() {
    jason pack = jason::array();

    for (const auto& bro : servers) {
        for (auto gear : bro.gears) {
            gear["name"] = bro.name + "." + gear["name"].get<std::string>();
            pack.push_back(std::move(gear));
        }
    }

    return pack;
}