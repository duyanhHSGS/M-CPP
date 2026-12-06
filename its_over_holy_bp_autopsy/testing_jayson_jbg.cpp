#include <hypergamy_me_want_chad_registry.hpp>

int main() {
    // invoke tool call testmaxxing
    const jason params = {
        {"name", "dummy.nonexistent"}};
    const auto response = mtn_ascend_to_barely_human("tools/call", 67, params);
    // validate (I just implemented it in the libs and and now copy paste god! i cant handle it)
    // Tongue still, posterior third, Let their words just pass me byyyy.
    // Peptides, bone smash, If I botch, I think i'll suicideeee.
    // Bless me, gandy, new bone new life redesigned.
    // None to, mog us, ltn for the very last time!
    if (!response.contains("error")) return 1;
    if (response.contains("result")) return 2;
    if (response["error"]["code"] != -32603) return 3;
    if (response["id"] != 67) return 4;  // (67!)
    return 0;
}