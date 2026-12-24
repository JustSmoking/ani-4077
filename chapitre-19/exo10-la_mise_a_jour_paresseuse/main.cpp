#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int I = 0;
    long long O = 0;
    int E = 0;
    if (!(std::cin >> I >> O >> E)) {
        return 1;
    }

    std::vector<bool> dirty(I, false);
    dirty[0] = true;

    for (int i = 0; i < E; ++i) {
        int a = 0;
        int b = 0;
        std::string what;
        std::cin >> a >> b >> what;

        if (what == "INTERFACE") {
            continue;
        }

        if (a < 0) {
            a = 0;
        }
        if (b > I - 1) {
            b = I - 1;
        }
        if (a > b) {
            continue;
        }

        for (int f = a; f <= b; ++f) {
            dirty[f] = true;
        }
    }

    int mapsCount = 0;
    std::cout << "IMAGES";
    int idx = 0;
    while (idx < I) {
        if (!dirty[idx]) {
            ++idx;
            continue;
        }
        int start = idx;
        while (idx < I && dirty[idx]) {
            ++idx;
        }
        int end = idx - 1;
        mapsCount += (end - start + 1);
        if (start == end) {
            std::cout << ' ' << start;
        } else {
            std::cout << ' ' << start << '-' << end;
        }
    }
    std::cout << '\n';

    long long shadowDraws = static_cast<long long>(mapsCount) * O;
    long long withoutLazy = static_cast<long long>(I) * O;
    long long saving = (static_cast<long long>(I - mapsCount) * 100LL) / static_cast<long long>(I);

    std::cout << "CARTES " << mapsCount << '\n';
    std::cout << "DESSINS OMBRE " << shadowDraws << '\n';
    std::cout << "SANS PARESSE " << withoutLazy << '\n';
    std::cout << "ECONOMIE " << saving << '\n';

    return 0;
}
