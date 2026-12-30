#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

int main() {
    std::vector<int> v{3, 1, 2};
    std::sort(v.begin(), v.end(), [](int a, int b) { return a < b; });
    std::map<std::string, std::unique_ptr<int>> m;
    m["uno"] = std::make_unique<int>(1);
    for (const auto& [clave, valor] : m) {
        std::cout << clave << " -> " << *valor << '\n';
    }
    return v.front() == 1 ? 0 : 1;
}
