#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    double e = 0.0;
    int c = 0;
    double P = 0.0;
    double b = 0.0;
    int K = 0;
    if (!(std::cin >> e >> c >> P >> b >> K)) {
        return 1;
    }

    double texelWidth = (2.0 * e) / static_cast<double>(c);
    double pi = std::acos(-1.0);

    int firstConst = -1;
    int firstSlope = -1;

    for (int i = 0; i < K; ++i) {
        int a = 0;
        std::cin >> a;

        double rad = static_cast<double>(a) * pi / 180.0;
        double need = (texelWidth / 2.0) * std::tan(rad) / (P - 0.1);
        double slopeBias = b * (0.35 + 1.65 * (1.0 - std::cos(rad)));

        bool constAcne = (b < need);
        bool slopeAcne = (slopeBias < need);

        if (constAcne && firstConst == -1) {
            firstConst = a;
        }
        if (slopeAcne && firstSlope == -1) {
            firstSlope = a;
        }

        std::printf("ANGLE %d BESOIN %.6f CONSTANT %s PENTE %s\n",
                    a,
                    need,
                    constAcne ? "ACNE" : "OK",
                    slopeAcne ? "ACNE" : "OK");
    }

    if (firstConst == -1) {
        std::printf("PREMIERE ACNE CONSTANT AUCUNE\n");
    } else {
        std::printf("PREMIERE ACNE CONSTANT %d\n", firstConst);
    }

    if (firstSlope == -1) {
        std::printf("PREMIERE ACNE PENTE AUCUNE\n");
    } else {
        std::printf("PREMIERE ACNE PENTE %d\n", firstSlope);
    }

    return 0;
}
