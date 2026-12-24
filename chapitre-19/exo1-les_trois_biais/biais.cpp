#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Fragment {
    double nx;
    double ny;
    double nz;
    double lx;
    double ly;
    double lz;
    double z;
    double d;
    std::string state;
};

int main() {
    int B = 0;
    if (!(std::cin >> B)) {
        return 1;
    }

    if (B == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<std::string> biasRaw(B);
    std::vector<double> biasVal(B);
    for (int i = 0; i < B; ++i) {
        std::cin >> biasRaw[i];
        biasVal[i] = std::stod(biasRaw[i]);
    }

    int F = 0;
    std::cin >> F;

    std::vector<Fragment> fragments(F);
    for (int i = 0; i < F; ++i) {
        Fragment& f = fragments[i];
        std::cin >> f.nx >> f.ny >> f.nz >> f.lx >> f.ly >> f.lz >> f.z >> f.d >> f.state;
    }

    for (int i = 0; i < B; ++i) {
        double b = biasVal[i];
        int acne = 0;
        int peter = 0;
        int correct = 0;
        std::string verdicts;

        for (const Fragment& f : fragments) {
            double lenN = std::sqrt(f.nx * f.nx + f.ny * f.ny + f.nz * f.nz);
            double lenL = std::sqrt(f.lx * f.lx + f.ly * f.ly + f.lz * f.lz);
            double dotNL = (f.nx * f.lx + f.ny * f.ly + f.nz * f.lz) / (lenN * lenL);
            double c = -dotNL;
            if (c < 0.0) {
                c = 0.0;
            }
            double slope = 1.0 - c;
            double bEff = b * (0.35 + 1.65 * slope);

            bool inShadow = (f.z - bEff > f.d);
            verdicts += inShadow ? 'O' : 'S';

            if (f.state == "SOLEIL" && inShadow) {
                ++acne;
            } else if (f.state == "OMBRE" && !inShadow) {
                ++peter;
            } else {
                ++correct;
            }
        }

        if (F == 0) {
            verdicts = "AUCUN";
        }

        std::cout << "BIAIS " << biasRaw[i]
                  << " ACNE " << acne
                  << " PETER " << peter
                  << " JUSTES " << correct
                  << " VERDICTS " << verdicts << '\n';
    }

    return 0;
}
