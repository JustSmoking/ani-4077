#include <cmath>
#include <iostream>
#include <vector>

struct Box {
    double x0;
    double z0;
    double x1;
    double z1;
    double h;
};

int main() {
    int N = 0;
    double e = 0.0;
    double H = 0.0;
    int B = 0;
    if (!(std::cin >> N >> e >> H >> B)) {
        return 1;
    }

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Box> boxes(B);
    for (int k = 0; k < B; ++k) {
        std::cin >> boxes[k].x0 >> boxes[k].z0 >> boxes[k].x1 >> boxes[k].z1 >> boxes[k].h;
    }

    int counts[10] = {0};
    std::vector<bool> seen(B, false);

    for (int j = 0; j < N; ++j) {
        double z = -e + (static_cast<double>(j) + 0.5) * 2.0 * e / static_cast<double>(N);
        for (int i = 0; i < N; ++i) {
            double x = -e + (static_cast<double>(i) + 0.5) * 2.0 * e / static_cast<double>(N);

            double bestH = 0.0;
            int bestBox = -1;

            for (int k = 0; k < B; ++k) {
                const Box& b = boxes[k];
                if (b.h >= H) {
                    continue;
                }
                if (x >= b.x0 && x <= b.x1 && z >= b.z0 && z <= b.z1) {
                    if (b.h > bestH) {
                        bestH = b.h;
                        bestBox = k;
                    }
                }
            }

            if (bestBox != -1) {
                seen[bestBox] = true;
            }

            double d = (H - bestH) / H;
            int g = static_cast<int>(std::floor(d * 9.0 + 0.5));
            if (g < 0) {
                g = 0;
            }
            if (g > 9) {
                g = 9;
            }
            ++counts[g];
            std::cout << g;
        }
        std::cout << '\n';
    }

    std::cout << "NIVEAUX";
    for (int g = 0; g <= 9; ++g) {
        if (counts[g] > 0) {
            std::cout << ' ' << g << ':' << counts[g];
        }
    }
    std::cout << '\n';

    int seenCount = 0;
    for (bool s : seen) {
        if (s) {
            ++seenCount;
        }
    }
    std::cout << "OBJETS VUS " << seenCount << " SUR " << B << '\n';

    return 0;
}
