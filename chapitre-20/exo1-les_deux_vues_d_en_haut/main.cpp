#include <cmath>
#include <iostream>

struct Vec2 {
    double x;
    double z;
};

static double dot(Vec2 a, Vec2 b) {
    return a.x * b.x + a.z * b.z;
}

int main() {
    double cx = 0.0;
    double cz = 0.0;
    double dx = 0.0;
    double dz = 0.0;
    if (!(std::cin >> cx >> cz >> dx >> dz)) {
        return 1;
    }

    double halfDeg = 0.0;
    double nearDist = 0.0;
    double farDist = 0.0;
    std::cin >> halfDeg >> nearDist >> farDist;

    double x0 = 0.0;
    double z0 = 0.0;
    double step = 0.0;
    int L = 0;
    int C = 0;
    double r = 0.0;
    std::cin >> x0 >> z0 >> step >> L >> C >> r;

    if (L == 0 || C == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    double len = std::sqrt(dx * dx + dz * dz);
    Vec2 d = {dx / len, dz / len};
    Vec2 g = {-d.z, d.x};

    double pi = std::acos(-1.0);
    double rad = halfDeg * pi / 180.0;
    double s = std::sin(rad);
    double co = std::cos(rad);

    Vec2 n1 = {s * d.x - co * g.x, s * d.z - co * g.z};
    Vec2 n2 = {s * d.x + co * g.x, s * d.z + co * g.z};

    int kept = 0;
    int culled = 0;

    for (int i = 0; i < L; ++i) {
        double oz = z0 + static_cast<double>(i) * step;
        for (int j = 0; j < C; ++j) {
            double ox = x0 + static_cast<double>(j) * step;
            Vec2 v = {ox - cx, oz - cz};

            double d1 = dot(n1, v);
            double d2 = dot(n2, v);
            double dNear = dot(d, v) - nearDist;
            double dFar = farDist - dot(d, v);

            if (d1 < -r || d2 < -r || dNear < -r || dFar < -r) {
                ++culled;
                std::cout << '.';
            } else {
                ++kept;
                std::cout << '#';
            }
        }
        std::cout << '\n';
    }

    int total = L * C;
    int percent = (culled * 100) / total;
    std::cout << "GARDES " << kept << " ELIMINES " << culled << " POURCENT " << percent << '\n';

    return 0;
}
