#include <algorithm>
#include <cmath>
#include <iostream>
#include <set>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    std::vector<std::vector<int>> map(N, std::vector<int>(N, 0));
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            std::cin >> map[r][c];
        }
    }

    int b = 0;
    int F = 0;
    std::cin >> b >> F;

    std::set<int> intermediates;

    for (int k = 0; k < F; ++k) {
        double x = 0.0;
        double y = 0.0;
        int z = 0;
        std::cin >> x >> y >> z;

        if (z > 1000 || x < 0.0 || x > 1.0 || y < 0.0 || y > 1.0) {
            std::cout << k << " HORS\n";
            continue;
        }

        int col = std::clamp(static_cast<int>(std::floor(x * N)), 0, N - 1);
        int row = std::clamp(static_cast<int>(std::floor(y * N)), 0, N - 1);

        int seul = (z - b > map[row][col]) ? 1 : 0;
        int q = 0;

        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                int rr = std::clamp(row + dr, 0, N - 1);
                int cc = std::clamp(col + dc, 0, N - 1);
                if (z - b > map[rr][cc]) {
                    ++q;
                }
            }
        }

        if (q > 0 && q < 9) {
            intermediates.insert(q);
        }

        std::cout << k << " SEUL " << seul << " FILTRE " << q << "/9\n";
    }

    std::cout << "INTERMEDIAIRES " << intermediates.size() << '\n';

    return 0;
}
