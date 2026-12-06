#include <hypergamy_me_want_chad_registry.hpp>

int main() {
    // invoke tool call testmaxxing
    const jason params = {
        {"name", "dummy.nonexistent"}};
    const auto response =
        mtn_ascend_to_barely_human(
            "tools/call", 67, params);

    if (!response.contains("error"))
        return 1;
    if (response.contains("result"))
        return 2;
    if (response["error"]["code"] != -32603)
        return 3;
    if (response["id"] != 67)
        return 4;
    return 0;
}