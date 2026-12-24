#include <cstdint>
#include <iostream>
#include <numeric>

int main() {
    long long B = 0;
    int N = 0;
    if (!(std::cin >> B >> N)) {
        return 1;
    }

    bool hasPrev = false;
    long long prevSide = 0;

    for (int i = 0; i < N; ++i) {
        long long c = 0;
        std::cin >> c;

        if (c < 1) {
            std::cout << "COTE " << c << " INVALIDE\n";
            continue;
        }

        long long texels = c * c;
        long long bytes = texels * 4LL;
        bool fits = (bytes <= B);

        std::cout << "COTE " << c
                  << " TEXELS " << texels
                  << " OCTETS " << bytes
                  << " BUDGET " << (fits ? "OUI" : "NON");

        if (hasPrev) {
            long long g = std::gcd(c, prevSide);
            long long rCur = c / g;
            long long rPrev = prevSide / g;
            long long num = rCur * rCur;
            long long den = rPrev * rPrev;
            if (den == 1) {
                std::cout << " FACTEUR " << num;
            } else {
                std::cout << " FACTEUR " << num << '/' << den;
            }
        }
        std::cout << '\n';

        hasPrev = true;
        prevSide = c;
    }

    if (B < 4) {
        std::cout << "PLUS GRAND COTE AUCUN\n";
    } else {
        long long maxSide = 1;
        while (true) {
            long long nextSide = maxSide * 2;
            long long limit = B / 4;
            if (nextSide > limit / nextSide) {
                break;
            }
            maxSide = nextSide;
        }
        std::cout << "PLUS GRAND COTE " << maxSide << '\n';
    }

    return 0;
}
