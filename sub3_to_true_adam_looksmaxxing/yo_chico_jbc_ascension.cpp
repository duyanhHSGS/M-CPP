#include <chad_JBG_harness.hpp>
#include <csignal>
#include <hypergamy_me_want_chad_registry.hpp>
#include <thread>

// the peps is ghk!
foid retatrutide(int peptide) {
    while (true) {
        std::string subhuman;
        auto syringe = inject_peptides(peptide, &subhuman);  // key!
        if (syringe < 0) {
            puke("Receive failed!", "ERROR");
            break;
        }
        if (syringe == 0) break;

        auto frame = look_at_the_frame_of(subhuman);
        puke(frame, "REQUEST");
        auto retatrutide_injected_to_belly =
            annihilate_foid_brutally(frame).dump();
        puke(retatrutide_injected_to_belly, "RESPONSE");
        std::string chad =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/json\r\n"
            "Content-Length: " +
            std::to_string(retatrutide_injected_to_belly.size()) +
            "\r\n\r\n" +
            retatrutide_injected_to_belly;

        if (eject_peptides(peptide, chad) <= 0) {
            puke("ejection failed!", "ERROR");
            break;
        }
        // TODO: use if ejected later.
    }
    puke("chad ghosting! he goes bye bye", "INFO");
    close(peptide);  // clear enough! thanks linus for making it an actual verb bro
}

int main(int argc, char* argv[]) {
    std::signal(SIGPIPE, SIG_IGN);
    // tje mcp subprocess can exit, it kills the fucking school
    // the sugpipe broken pipe, ignore signal is needed
    // security man
    if (argc != 2) {
        puke("Use like this: m-cpp <config.json>", "ERROR");
        return 1;
    }
    const auto config = load_config(argv[1]);
    if (!load_legal_gears(config)) {
        puke("the gears are illegal!", "ERROR");
        return 1;
    }
    if (!register_bp_club(config)) {
        puke("BP clup shut down by sir principle!", "ERROR");
        return 1;
    }
    puke("MCP servers registered! wellcome to BP brothers", "INFO");

    auto bitch = make_house_for_human_trafficing_at_port(6776);  // 67!
    if (bitch == failure) return reinterpret_cast<int64_t>("foid dies! i hate them");
    puke("port 6776 (*angry bird emoji listening)", "INFO");
    // waits for delivery ! peptide connect! toprepare injecyton holy injection
    while (true) {
        auto peptide = make_connected_peptide_from_murdering(bitch);  // it should freeze here! good!
        if (peptide == failure) return failure;                       // end server! TODO: make proper handling chadness
        // it waits for sth to connect to this foid!
        // use net cat! nc 127.0.0.1 6969 and it unfroze
        puke("hookup established! sth was inserted!");
        // starts here! the loop!
        std::thread(retatrutide, peptide).detach();
    }
    return 0;
}