#include <iostream>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    std::vector<int> parent(N, -1);
    for (int i = 0; i < N; ++i) {
        std::cin >> parent[i];
    }

    int F = 0;
    std::cin >> F;

    std::vector<bool> dirty(N, true);
    long long totalRecalc = 0;

    for (int f = 1; f <= F; ++f) {
        int k = 0;
        std::cin >> k;

        long long examined = 0;
        for (int m = 0; m < k; ++m) {
            int idx = 0;
            std::cin >> idx;
            dirty[idx] = true;
            for (int j = idx + 1; j < N; ++j) {
                ++examined;
                if (parent[j] != -1 && dirty[parent[j]]) {
                    dirty[j] = true;
                }
            }
        }

        long long recalc = 0;
        for (int j = 0; j < N; ++j) {
            if (dirty[j]) {
                ++recalc;
                dirty[j] = false;
            }
        }

        totalRecalc += recalc;
        std::cout << "IMAGE " << f
                  << " RECALCULES " << recalc
                  << " EXAMINES " << examined << '\n';
    }

    long long withoutFlag = static_cast<long long>(N) * static_cast<long long>(F);
    std::cout << "TOTAL " << totalRecalc << " SANS-DRAPEAU " << withoutFlag << '\n';

    return 0;
}
