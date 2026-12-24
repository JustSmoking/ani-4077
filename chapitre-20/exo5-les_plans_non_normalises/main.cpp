#include <array>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

struct Plane {
    std::string name;
    double a;
    double b;
    double c;
    double d;
};

static Plane addP(const std::string& name, const std::array<double, 4>& u, const std::array<double, 4>& v) {
    return {name, u[0] + v[0], u[1] + v[1], u[2] + v[2], u[3] + v[3]};
}

static Plane subP(const std::string& name, const std::array<double, 4>& u, const std::array<double, 4>& v) {
    return {name, u[0] - v[0], u[1] - v[1], u[2] - v[2], u[3] - v[3]};
}

static std::string testSphere(const std::array<Plane, 6>& planes, double x, double y, double z, double r) {
    for (const Plane& p : planes) {
        double dist = p.a * x + p.b * y + p.c * z + p.d;
        if (dist < -r) {
            return p.name;
        }
    }
    return "GARDE";
}

int main() {
    double fovDeg = 0.0;
    double aspect = 0.0;
    double nearDist = 0.0;
    double farDist = 0.0;
    if (!(std::cin >> fovDeg >> aspect >> nearDist >> farDist)) {
        return 1;
    }

    double pi = std::acos(-1.0);
    double f = 1.0 / std::tan((fovDeg * pi / 180.0) / 2.0);
    double A = (farDist + nearDist) / (nearDist - farDist);
    double B = (2.0 * farDist * nearDist) / (nearDist - farDist);

    std::array<double, 4> L0 = {f / aspect, 0.0, 0.0, 0.0};
    std::array<double, 4> L1 = {0.0, f, 0.0, 0.0};
    std::array<double, 4> L2 = {0.0, 0.0, A, B};
    std::array<double, 4> L3 = {0.0, 0.0, -1.0, 0.0};

    std::array<Plane, 6> rawPlanes = {{
        addP("GAUCHE", L3, L0),
        subP("DROITE", L3, L0),
        addP("BAS", L3, L1),
        subP("HAUT", L3, L1),
        addP("PROCHE", L3, L2),
        subP("LOINTAIN", L3, L2)
    }};

    std::array<Plane, 6> normPlanes;
    for (int i = 0; i < 6; ++i) {
        const Plane& p = rawPlanes[i];
        double len = std::sqrt(p.a * p.a + p.b * p.b + p.c * p.c);
        normPlanes[i] = {p.name, p.a / len, p.b / len, p.c / len, p.d / len};
        std::printf("%s %.4f\n", p.name.c_str(), len);
    }

    int N = 0;
    std::cin >> N;
    if (N == 0) {
        std::printf("AUCUNE SPHERE\n");
        return 0;
    }

    int aTort = 0;
    int enTrop = 0;
    for (int k = 1; k <= N; ++k) {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
        double r = 0.0;
        std::cin >> x >> y >> z >> r;

        std::string vNorm = testSphere(normPlanes, x, y, z, r);
        std::string vRaw = testSphere(rawPlanes, x, y, z, r);

        if (vNorm == "GARDE" && vRaw != "GARDE") {
            ++aTort;
        }
        if (vNorm != "GARDE" && vRaw == "GARDE") {
            ++enTrop;
        }

        std::printf("%d %s %s\n", k, vNorm.c_str(), vRaw.c_str());
    }

    std::printf("A-TORT %d EN-TROP %d\n", aTort, enTrop);

    return 0;
}
