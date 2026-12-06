#pragma once

#include <array>
#include <chad_JBG_harness.hpp>
#include <iostream>
#include <true_adam_halo_overlord.hpp>
#include <unordered_map>

using Handler = jason (*)(const jason&);
// cpp trick here, handler = pointer to fucktion
// which returns jason, params are jason.
// this is new to me as fuck!
// genericly, its this example
// jason example(const jason& params) {return air;}
// handler is a pointer, its value should be random shit 64 bits
// puke(reinterpret_cast<uint64_t>(some handler here))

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

struct deformity {
    int code;
    std::string_view message;
};

inline constexpr std::array<deformity, 5>
    deformities{
        {{-32603, "something explodes! society is far from saving"},
         {-32700, "subhuman is malformed, just give birth to another and hope hes sean o' pry"},
         {-32600, "request is being mogged"},
         {-32601, "there is no such methods!"},
         {-32602, "params are wrong"}}};

inline auto
deformed_subhuman(int deformed, const jason& id = nullptr) {
    if (deformed < 0 || static_cast<std::size_t>(deformed) >= deformities.size()) deformed = 0;
    const auto& deforming = deformities[deformed];

    jason sub_subhuman = {
        {"jsonrpc", "2.0"},
        {"error", {{"code", deforming.code}, {"message", deforming.message}}},
        {"id", id}};
    return sub_subhuman;
}

inline jason ping(const jason&) {
    return air;
}

inline jason echo(const jason& params) {
    return params;
}

inline jason tools_list(const jason&) {
    return jason{{"tools", pack_gears_together()}};
}
// legendary code! many many wrappers, exhausting validation cope
inline jason tools_call(const jason& params) {
    auto* bro = authorized_gear_owner(params);
    if (bro == nullptr) return nullptr;  // fuck
    const auto& name = params["name"].get_ref<const std::string&>();
    auto gear = std::string_view{name}.substr(name.find('.') + 1);
    auto arguments = params.value("arguments", jason::object());
    return call_gear(*bro, gear, arguments);
}

// registry of methods, compile time
inline const std::unordered_map<std::string_view, Handler>
    registry{
        {"ping", &ping},  // can use function as a reference now! holy
        {"echo", &echo},
        {"tools/list", &tools_list},
        {"tools/call", &tools_call}};

inline jason mtn_ascend_to_barely_human(std::string_view method, const jason& id, const jason& params) {
    // actually call the thing
    auto it = registry.find(method);
    // there is no method!
    if (it == registry.end()) return deformed_subhuman(3, id);
    // Tongue still, posterior third, Let their words just pass me byyyy.
    // Peptides, bone smash, If I botch, I think i'll suicideeee.
    // Bless me, gandy, new bone new life redesigned.
    // None to, mog us, ltn for the very last time!
    auto result = it->second(params);                // call the func, holy iq
    if (method == "tools/call" && result.is_null())  // mog academy
        return deformed_subhuman(0, id);
    return jason{
        {"jsonrpc", "2.0"},
        {"result", std::move(result)},
        {"id", id}};
}

// i need to parse this fucking hypergamous foid shit so its tfd
inline auto annihilate_foid_brutally(std::string_view tfd) {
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

    // extracct
    std::string_view method = female_android["method"].get_ref<const std::string&>();
    const auto& id = female_android["id"];
    auto params = female_android.value("params", air);

    return mtn_ascend_to_barely_human(method, id, params);
    // TODO: ascend later! im too tired

    // place holder, human starts at statically mtn
    // due to subhumanic lifestyle and wokes
    // its sadly ltn, fuck my entire life
    // jason success = {
    //     {"jsonrpc", "2.0"},
    //     {"result", 25},  // 25 max!
    //     {"id", id}};
    // return success;
}
