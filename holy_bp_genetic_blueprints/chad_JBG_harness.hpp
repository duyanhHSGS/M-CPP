#pragma once
// this harness is meant to be the bottom food chain of nature
// this harness imports nothing from the grand project
// as a loser incelic sub subhuman he is

#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <syncstream>

// holy dicktionary
using foid = void;
inline constexpr auto ipv4 = AF_INET;     // value is (int) 2 holy
inline constexpr auto tcp = SOCK_STREAM;  // value is int 1
using generic_address = sockaddr;
using generic_address_address = sockaddr*;  // generic lunix morpher
inline constexpr auto default_protocol = 0;
inline constexpr auto failure = -1;
// inline constexpr auto success = 0; // TODO: i may remove this
using ipv4_address = sockaddr_in;                     // exactly what it means
using port_number = in_port_t;                        // port number
inline constexpr auto localhost = INADDR_LOOPBACK;    // 0x7f000001 or 127.0.0.1
inline constexpr auto morphing_address = INADDR_ANY;  // 0.0.0.0

// holy prints
inline foid puke(
    std::string_view message,
    std::string_view level = "GENERAL") {  // holy compat
    // use puke("yo chad!")
    // use puke("yo chad!", "INFO")
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
    localtime_r(&time, &tm);

    std::osyncstream(std::cout)  // must use this or gobberish
        << "[" << std::put_time(&tm, "%F %T") << "] "
        << "[" << level << "] "
        << message << '\n';

    // it prints [2067-11-11 16:11:02] [GENERAL] yo chads!
    // it prints [2067-11-11 16:11:02] [INFO] can i get another mango?
    // it prints [2067-11-11 16:11:02] [GENERAL] yo chads!
}
// TODO: make this shit DEBUG compiled exclusive, fuck it! i want it to be fast later
// if ndebug, dissapear or something like that
inline auto& ip_type(ipv4_address& a) {
    return a.sin_family;
}
inline auto& portugul(ipv4_address& a) {
    return a.sin_port;
}
inline auto& ip_actual(ipv4_address& a) {
    return a.sin_addr.s_addr;  // fuck the one who name this bullshit
}
inline auto to_portugul(uint16_t _port) {
    return htons(_port);
}

// socket
inline auto get_bitches() {                      // spam inline constexpr for chad
    return socket(ipv4, tcp, default_protocol);  // cp! 25 max cheese pizza
}  // it returns an int for a bitch
// usually file descriptor (foid)

// bind
inline auto hookup(int bitch, ipv4_address& addr) {
    return bind(bitch, reinterpret_cast<generic_address_address>(&addr), sizeof(addr));
    // hook up now is for ipv4 because the lesson binds me
}

// listen

// accept
inline auto make_connected_peptide_from_murdering(int bitch) {
    // exactly what i meant! who named it "accept" as a verb bro?!!?
    return accept(bitch, nullptr, nullptr);
}

inline auto get_DNA_length(std::string_view face) {
    auto mandible = face.find("Content-Length: ");
    // TODO: do like if (mandible == std::string::npos) exit_program(); // TODO: chad do whatever chad wants
    mandible += 16;
    auto ramus = face.find("\r\n", mandible);
    auto DNA = face.substr(mandible, ramus - mandible);  // should be a number
    return std::stoull(std::string{DNA});
}

// ascend this http chad. TODO.
// POST / HTTP/1.1
// Host: localhost:6776
// Content-Length: 12345
// Content-Type: application/json

// me want chad
inline bool psl_rating(std::string_view chad) {
    auto hyoid = chad.find("\r\n\r\n");  // true? htn becomes chad!
    // finds first \r\n\r\n,
    // before it is face, after it is frame
    if (hyoid == std::string_view::npos) return false;
    // built in dna cpp 25 max
    auto face = std::string_view{chad}.substr(0, hyoid);
    // frame = chad.substr(hyoid + 4);
    // suicie if you have low hyoid, its not your fault auto DNA_LENGTH = get_DNA_length(frame);
    auto DNA_LENGTH = get_DNA_length(face);
    return chad.size() - (hyoid + 4) >= DNA_LENGTH;
}

inline std::string_view look_at_the_frame_of(std::string_view chad) {
    auto hyoid = chad.find("\r\n\r\n");
    if (hyoid == std::string_view::npos)
        return {};
    return chad.substr(hyoid + 4);
}

// this shi waits for injection, auto halt here to inject
// streams from peptide, and inject it into chad!
inline auto inject_peptides(int peptide, std::string* chad) {
    // chad is the accumulating string
    std::string htn("");  // htn is the recieved string
    ssize_t syringe = static_cast<ssize_t>(0);
    while (!psl_rating(*chad)) {  // >5 psl = human, else subhuman
        htn.resize(4096);
        syringe = recv(peptide, htn.data(), htn.size(), 0);
        if (syringe <= 0)
            return syringe;
        htn.resize(syringe);
        *chad += htn;
    }
    // puke("holy injection");
    return syringe;
}

inline ssize_t eject_peptides(int peptide, std::string_view chad) {
    // cant use auto return type sad! there is failure (int) and ssize t, how jesus
    auto syringe = static_cast<ssize_t>(0);  // tje return type of send(...)
    // this syring should equals 0 please.
    size_t limb_lengthening = 0;  // sent bytes! holy iq
    // puke("holy ejection! ejected:");
    // puke(*chad);
    // probem: tcp is complete bullshit, it may not send all of it!
    while (limb_lengthening < chad.size()) {  // 1 char may = 1 byte, hopefullyl
        syringe = send(peptide, chad.data() + limb_lengthening, chad.size() - limb_lengthening, 0);
        // send bytes from what was sent before! so plus limb lengthening
        // send what was remaining, so it minus limb, wow, holy height
        if (syringe <= 0) return static_cast<ssize_t>(failure);  // TODO: handle it differently
        limb_lengthening += syringe;
        // holy iq
    }
    return static_cast<ssize_t>(limb_lengthening);
}

// illness: make bitvh -> make address for bitch -> hookup
// make peptides -> inject -> eject

inline auto make_house_for_human_trafficing_at_port(int portul) {
    auto bitch = get_bitches();
    if (bitch == failure) return failure;
    ipv4_address i4{};   // null them
    ip_type(i4) = ipv4;  // obvious, who tf in lunix not initialize this?
    portugul(i4) = to_portugul(portul);
    ip_actual(i4) = morphing_address;
    if (hookup(bitch, i4) == failure) return failure;  // should close bitch too but who cares
    if (listen(bitch, 99999) == failure) return failure;
    // lunix: make btch a listening fd, not the verb listen
    // idk who named it, i cant be human i am subhuman
    // 99999 connection requests will be queued before further requests are refused.
    // exactly as lunix says
    // should close bitch too but who cares. i4 is out of scope? it seems
    // TODO: do it!
    return bitch;
}