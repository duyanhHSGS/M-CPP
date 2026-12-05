#pragma once

#include <fcntl.h>
#include <sys/wait.h>

#include <chad_JBG_harness.hpp>
#include <cstdint>
#include <string>
#include <vector>

inline auto replace_bitches_with_gears(auto bitch, auto gear) {
    return dup2(bitch, gear);
}

// small helper
inline auto make_argv(std::string& path, std::vector<std::string>& args) {
    std::vector<char*> argv;
    argv.reserve(args.size() + 2);  // must be! the exe and the null ptr terminating
    argv.push_back(path.data());    // this is the exe
    for (auto& arg : args) {
        argv.push_back(arg.data());  // this is the middle meat
    }
    argv.push_back(nullptr);  // this is the null
    return argv;
}

// female android >> 100 foids
// just get a foid, replace its brain with
// deepseek and its 100 times more useful
// tfd project will execute this, solving society
inline auto start_female_android(
    //  std::string_view path, // i cant abuse it anymore, fuck linux
    const std::string& path,
    const std::vector<char*>& argv) {
    return execv(path.c_str(), argv.data());
}  // holy iq

// i am crying, poor ineffa
[[noreturn]] inline void euthanize_female_android() {
    _exit(127);
}

struct MCP_kid {
    pid_t pid;
    int write_fd;
    int read_fd;
    uint64_t next_id = 1;
};
// MCP_kid{-1, -1, -1} for failed androids

inline auto spawn_holy_genetic_kid(std::string& path, std::vector<std::string>& args) {
    auto argv = make_argv(path, args);
    int snipe[2];
    // m-cpp writes [1], kid reads [0], mcpp mogs kid
    int be_mogged[2];
    // kid writes [1], mcpp reads [0], kid mogs back!
    // kid got mogged by hunter eye!

    // check if chad n kid alive, we need
    // them to be alive, there is no kid
    // there is no chad! world needs chad
    if (pipe2(snipe, O_CLOEXEC) == -1) {  // close on execute
        return MCP_kid{-1, -1, -1};
    }

    if (pipe2(be_mogged, O_CLOEXEC) == -1) {  // its value is 2 mil
        close(snipe[0]);
        close(snipe[1]);
        return MCP_kid{-1, -1, -1};
    }

    auto kid_id = fork();
    if (kid_id == -1) {
        // down syndrome, abortion code here
        close(snipe[0]);
        close(snipe[1]);
        close(be_mogged[0]);
        close(be_mogged[1]);
        return MCP_kid{-1, -1, -1};
    }

    // i fucking love this code!
    // its geometry dash dual mode
    // its literally it
    if (kid_id == 0) {
        // kid here, close the chad side
        // kid take accutane and give accutane
        close(snipe[1]);
        close(be_mogged[0]);

        // dupe 2, redirecht the bitches to stdin and out
        if (replace_bitches_with_gears(snipe[0], STDIN_FILENO) == -1) euthanize_female_android();
        if (replace_bitches_with_gears(be_mogged[1], STDOUT_FILENO) == -1) euthanize_female_android();
        close(snipe[0]);
        close(be_mogged[1]);

        start_female_android(path, argv);
        euthanize_female_android();
    } else {
        // chad
        // chad here, close the kid side
        // chad take dutasteride and give dutasteride
        close(snipe[0]);
        close(be_mogged[1]);
        return MCP_kid{kid_id, snipe[1], be_mogged[0]};
    }
}
inline auto send_kid_to_female_android(MCP_kid& kid, std::string_view chad) {
    auto syringe = static_cast<ssize_t>(0);  // return type of write
    size_t limb_lengthening = 0;             // written bytes

    // probem: io is complete bullshit, it may not write all of it!
    while (limb_lengthening < chad.size()) {  // 1 char may = 1 byte, hopefullyl
        syringe = write(kid.write_fd, chad.data() + limb_lengthening, chad.size() - limb_lengthening);
        // send bytes from what was sent before! so plus limb lengthening
        // send what was remaining, so it minus limb, wow, holy height
        if (syringe <= 0) return static_cast<ssize_t>(failure);  // TODO: handle it differently
        limb_lengthening += syringe;
        // holy iq
    }

    return static_cast<ssize_t>(limb_lengthening);
}

inline bool appeal_rating(std::string_view chad) {
    if (chad.find('\n') == std::string_view::npos) return false;
    return true;
}

inline auto receive_female_android(MCP_kid& kid, std::string& chad) {
    std::string htn("");  // htn is the recieved string
    ssize_t syringe = static_cast<ssize_t>(0);
    while (!appeal_rating(chad)) {  // good appeal = human, else subhuman
        htn.resize(4096);
        syringe = read(kid.read_fd, htn.data(), htn.size());
        if (syringe <= 0) return syringe;
        htn.resize(syringe);
        chad += htn;
    }
    return static_cast<ssize_t>(chad.size());
}

inline auto harvest_mango(std::string& chad) {
    auto pos = chad.find('\n');
    auto mango_seed = chad.substr(0, pos);
    chad.erase(0, pos + 1);
    return mango_seed;
}

inline void ground_kid(MCP_kid& kid) {
    // the kid with huge protential
    // is getting grounded
    close(kid.write_fd);
    close(kid.read_fd);
    // wait for him to go to the basement
    waitpid(kid.pid, nullptr, 0);
    // the basement has hammer
    // he can bonesmash his bizygomatics
    // until its prominent
    kid = MCP_kid{-1, -1, -1};
    // and may be he will be released
}