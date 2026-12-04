#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main() {
    std::string text = R"({"height":190})";

    auto chad = json::parse(text);

    std::cout << chad["height"] << '\n';

    auto result = chad.dump();

    std::cout << result << '\n';
}