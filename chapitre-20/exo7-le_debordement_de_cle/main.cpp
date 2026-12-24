#include <algorithm>
#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Item {
    std::string name;
    uint64_t key;
};

int main() {
    std::string mode;
    int N = 0;
    if (!(std::cin >> mode >> N)) {
        return 1;
    }

    if (N == 0) {
        std::printf("AUCUN\n");
        return 0;
    }

    const uint64_t MAX_DEPTH = (1ULL << 38) - 1ULL;
    const uint64_t MAT_MASK = 16777215ULL;

    std::vector<Item> items(N);
    int jumps = 0;

    for (int i = 0; i < N; ++i) {
        std::string name;
        uint64_t espace = 0;
        uint64_t materiau = 0;
        double depth = 0.0;
        std::cin >> name >> espace >> materiau >> depth;

        if (depth < 0.0) {
            depth = 0.0;
        }
        double scaled = depth * 1000.0;
        if (mode == "SATURE" && scaled > static_cast<double>(MAX_DEPTH)) {
            scaled = static_cast<double>(MAX_DEPTH);
        }

        uint64_t v = static_cast<uint64_t>(scaled);
        uint64_t key = (espace << 62) | (materiau << 38) | v;

        uint64_t readE = key >> 62;
        uint64_t readM = (key >> 38) & MAT_MASK;
        uint64_t readP = key & MAX_DEPTH;

        if (readE != espace || readM != materiau) {
            ++jumps;
        }

        items[i] = {name, key};

        std::printf("%s %016" PRIX64 " ESPACE %" PRIu64 " MATERIAU %" PRIu64 " PROFONDEUR %" PRIu64 "\n",
                    name.c_str(),
                    key,
                    readE,
                    readM,
                    readP);
    }

    std::stable_sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.key < b.key;
    });

    std::printf("ORDRE");
    for (const Item& it : items) {
        std::printf(" %s", it.name.c_str());
    }
    std::printf("\n");
    std::printf("SAUTS %d\n", jumps);

    return 0;
}
