#pragma once

#include <fstream>
#include <memory>
#include <mutex>
#include <nlohmann/json.hpp>
#include <oofy_doofy_mango_stdio_messenger.hpp>
#include <unordered_set>
#include <utility>
#include <vector>

using jason = nlohmann::json;
struct MCP_server {
    std::string name;
    MCP_kid kid;
    std::string chad = "";
    jason gears = nullptr;
    std::unique_ptr<std::mutex> loyalty = std::make_unique<std::mutex>();
    // this ensures 1 thread at a time, optional
};

inline std::vector<MCP_server> servers;  // TODO: use hashing
inline std::unordered_set<std::string> allowed_gears;

// load the legal gears! from file, this is intended to not being dynamic
// i want it i make it.
inline bool load_legal_gears(const jason& config) {
    if (!config.is_object())
        return false;
    std::unordered_set<std::string> legal;
    // i fucking hate validation, it solves small and long ass
    if (config.contains("allowed_tools")) {
        const auto& gears = config.at("allowed_tools");
        if (!gears.is_array())
            return false;
        for (const auto& gear : gears) {
            if (!gear.is_string())
                return false;
            const auto& name = gear.get_ref<const std::string&>();
            if (name.empty())
                return false;
            // actual code. how ironic
            legal.insert(name);
        }
    }

    allowed_gears = std::move(legal);
    return true;
}

inline bool gear_is_allowed(const std::string& name) {
    return allowed_gears.contains(name);
}

inline bool valid_gear_buying(const jason& params) {
    // its not even coding yet! this is not coding at all
    if (!params.is_object())
        return false;
    if (!params.contains("name") ||
        !params["name"].is_string())
        return false;
    if (params.contains("arguments") &&
        !params["arguments"].is_object())
        return false;
    // its not even real i am
    return true;
}

inline auto find_bro_with(std::string_view name) {
    for (auto& bro : servers) {
        if (bro.name == name)
            return &bro;
    }
    return static_cast<MCP_server*>(nullptr);  // fucking "auto"
}

inline bool bro_has_gear(const MCP_server& bro, std::string_view name) {
    for (const auto& gear : bro.gears) {
        if (gear["name"].get_ref<const std::string&>() == name)
            return true;
    }  // TODO: better use hashmaps
    return false;
}

inline MCP_server* who_owns_this_gear_question_mark(std::string_view name) {
    // this was fed, for example: bro1.ascend
    // ideally the function return address of bro1
    auto dot = name.find('.');
    if (dot == std::string_view::npos)
        return nullptr;
    auto bro_name = name.substr(0, dot);
    auto gear = name.substr(dot + 1);
    if (bro_name.empty() || gear.empty())
        return nullptr;

    auto* bro = find_bro_with(bro_name);
    if (bro == nullptr)
        return nullptr;
    if (!bro_has_gear(*bro, gear))
        return nullptr;

    return bro;
}

inline MCP_server* authorized_gear_owner(const jason& params) {
    if (!valid_gear_buying(params))
        return nullptr;

    const auto& name = params["name"].get_ref<const std::string&>();
    auto* bro = who_owns_this_gear_question_mark(name);
    // bro has the gear!
    if (bro == nullptr)
        return nullptr;
    if (!gear_is_allowed(name))
        return nullptr;
    // actual code
    return bro;
}
inline jason load_config(const std::string& path) {
    std::ifstream file(path);  // input file stream
    if (!file) return nullptr;
    auto config = jason::parse(file, nullptr, false);  // this is fucking hack!
    if (config.is_discarded()) return nullptr;
    return config;
}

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
    const auto& gears = result["tools"];

    for (const auto& gear : gears) {
        if (!gear.is_object() || !gear.contains("name") || !gear["name"].is_string())
            return nullptr;
    }  // the square root of "rope" is string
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

inline bool welcome_to_bp_brother(const std::string& name, std::string& path, std::vector<std::string>& args) {
    MCP_server bro{name, spawn_holy_genetic_kid(path, args)};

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

inline bool register_bp_club(const jason& config) {
    // validation shits, better end yourself than coding this shit
    if (!config.is_object() || !config.contains("mcpServers")) return false;
    const auto& club = config.at("mcpServers");
    if (!club.is_object()) return false;
    for (const auto& [name, bro] : club.items()) {
        if (name.empty() || name.find('.') != std::string::npos) return false;
        if (!bro.is_object() || !bro.contains("command") ||
            !bro.at("command").is_string() ||
            !bro.contains("args") ||
            !bro.at("args").is_array())
            return false;

        // command exists!
        const auto& command = bro.at("command").get_ref<const std::string&>();
        if (command.empty() || command.find('\0') != std::string::npos) return false;
        for (const auto& arg : bro.at("args")) {
            if (!arg.is_string() ||
                arg.get_ref<const std::string&>().find('\0') != std::string::npos)
                return false;
        }
        for (const auto& existing : servers) {
            if (existing.name == name) return false;
        }
    }

    // welcome all brothers. and what the fuck are you doing
    const auto original_size = servers.size();
    // ascend with mog academy idiot
    for (const auto& [name, bro] : club.items()) {
        auto path = bro.at("command").get<std::string>();
        auto args = bro.at("args").get<std::vector<std::string>>();
        if (!welcome_to_bp_brother(name, path, args)) {
            while (servers.size() > original_size) {
                ground_kid(servers.back().kid);
                servers.pop_back();
            }
            return false;
        }
    }
    return true;
}

inline jason inject_ghk_from_mcpp_to_bro(uint64_t id, std::string_view gear, const jason& arguments) {
    return jason{
        {"jsonrpc", "2.0"},
        {"id", id},
        {"method", "tools/call"},
        {"params", {{"name", gear}, {"arguments", arguments}}}};
}

inline jason call_gear(MCP_server& bro, std::string_view gear, const jason& arguments) {
    std::lock_guard guard(*bro.loyalty);  // needed for chad!
    // as 1000 foids vs loyalty
    const auto id = bro.kid.next_id++;

    // build it, from jason just be gay
    // to mcpp style
    auto request = inject_ghk_from_mcpp_to_bro(id, gear, arguments);
    if (!oofy_send_letter(bro.kid, request))
        return nullptr;

    auto response = stacy_receive_letter(bro.kid, bro.chad);
    if (!check_the_letter_if_its_ltn(response, id))
        return nullptr;
    return response["result"];
}