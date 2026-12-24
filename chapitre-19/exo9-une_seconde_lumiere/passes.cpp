#include <iostream>
#include <string>
#include <vector>

struct Pass {
    std::string type;
    long long targetId;
    long long colorId;
};

static void replayCache(const std::vector<Pass>& passes, bool useColorKey) {
    long long bound = 0;
    long long cache = 0;
    bool ok = true;

    std::cout << (useColorKey ? "CLE COULEUR" : "CLE CIBLE");

    for (const Pass& p : passes) {
        if (p.type == "OMBRE" || p.type == "COULEUR") {
            bound = p.targetId;
            cache = useColorKey ? p.colorId : p.targetId;
        } else {
            if (cache != 0) {
                bound = 0;
            }
            cache = 0;
            if (bound != 0) {
                ok = false;
            }
        }
        std::cout << ' ' << bound;
    }

    std::cout << ' ' << (ok ? "JUSTE" : "FAUX") << '\n';
}

int main() {
    long long M = 0;
    long long U = 0;
    int P = 0;
    if (!(std::cin >> M >> U >> P)) {
        return 1;
    }

    if (P == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Pass> passes;
    passes.reserve(P);

    long long shadowDraws = 0;
    long long totalDraws = 0;
    long long totalBytes = 0;
    long long targetCount = 0;

    for (int i = 0; i < P; ++i) {
        std::string kind;
        std::cin >> kind;

        if (kind == "OMBRE") {
            long long c = 0;
            std::cin >> c;
            ++targetCount;
            shadowDraws += M;
            totalDraws += M;
            totalBytes += c * c * 4LL;
            passes.push_back({kind, targetCount, 0});
        } else if (kind == "COULEUR") {
            long long w = 0;
            long long h = 0;
            std::cin >> w >> h;
            ++targetCount;
            totalDraws += M;
            totalBytes += w * h * 6LL;
            passes.push_back({kind, targetCount, 100LL + targetCount});
        } else {
            totalDraws += M + U;
            passes.push_back({kind, 0, 0});
        }
    }

    std::cout << "PASSES " << P << '\n';
    std::cout << "DESSINS OMBRE " << shadowDraws << " TOTAL " << totalDraws << '\n';
    std::cout << "OCTETS " << totalBytes << '\n';

    replayCache(passes, false);
    replayCache(passes, true);

    return 0;
}
