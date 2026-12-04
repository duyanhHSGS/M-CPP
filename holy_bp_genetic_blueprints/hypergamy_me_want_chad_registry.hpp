#pragma once

#include <chad_JBG_harness.hpp>
#include <iostream>
#include <nlohmann/json.hpp>

using jason = nlohmann::json;  // sonion!

// the jason that would be fed to m-cpp is looking like this
namespace hypergamous_foid {
// "jsonrpc": "2.0",
// "method": "add",
// "params": {"a": 10,"b": 20}, OR generic
// "id": 67
}

namespace humble_HTN {
// "jsonrpc" : "2.0",
// "result" : 30,  OR a generic result as jayson
// or an error, htn fails ascending to chad,
// he is ending himself, i cant solve society
// "id" : 67
}

inline const auto air = jason::object();

inline auto deformed_subhuman(int deformed) {
    int code;
    std::string message;
    // 1 means deformed
    // 2 means versioning
    switch (deformed) {
        case 1:
            code = -32700;
            message = "subhuman is malformed, just give birth to another and hope hes sean o' pry";
            break;
        case 2:
            code = -32600;
            message = "version is being mogged";
            break;
        default:
            code = -32603;
            message = "society is far from saving";
            break;
    }

    jason sub_subhuman = {
        {"jsonrpc", "2.0"},
        {"error", {{"code", code}, {"message", message}}},
        {"id", nullptr}};
    return sub_subhuman;
}

// i need to parse this fucking hypergamous foid shit so its tfd
inline auto annihilate_foid_brutally(const std::string& tfd) {
    // tfd is an http body

    // checkmaxxing!
    // auto female_android = jason::parse(tfd); // die hypergamy
    auto female_android = jason::parse(tfd, nullptr, false);
    // cant even parse
    if (female_android.is_discarded())
        return deformed_subhuman(1);
    // deformed
    if (!female_android.is_object())
        return deformed_subhuman(2);
    // version doesnt exist or its not chad
    // if (female_android["jsonrpc"] != "2.0")
    //     // return static_cast<jason>(NULL);
    //     return deformed_subhuman(2);
    if (!female_android.contains("jsonrpc") ||
        female_android.at("jsonrpc") != "2.0")
        return deformed_subhuman(2);
    // method doesnt exist or its subhuman
    if (!female_android.contains("method") ||
        !female_android.at("method").is_string())
        return deformed_subhuman(2);
    // id doesnt exist or its subhuman
    if (!female_android.contains("id") ||
        !(female_android.at("id").is_number_integer() ||
          female_android.at("id").is_string()))
        return deformed_subhuman(2);
    // params is there, but subhuman
    if (female_android.contains("params") &&
        !(female_android.at("params").is_object() ||
          female_android.at("params").is_array()))
        return deformed_subhuman(2);

    const auto& method = female_android["method"];
    const auto& id = female_android["id"];
    auto params = female_android.value("params", air);
    // return mtn_ascend_to_barely_human(method, id, params);
    // TODO: ascend later! im too tired

    // place holder, human starts at statically mtn
    // due to subhumanic lifestyle and wokes
    // its sadly ltn, fuck my entire life
    jason success = {
        {"jsonrpc", "2.0"},
        {"result", 25},  // 25 max!
        {"id", id}};
    return success;
}
