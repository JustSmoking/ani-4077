#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Plane {
    double a;
    double b;
    double c;
    double d;
};

static bool isOutside(const std::vector<Plane>& planes, double x, double y, double z, double q) {
    for (const Plane& p : planes) {
        if (p.a * x + p.b * y + p.c * z + p.d < -q) {
            return true;
        }
    }
    return false;
}

int main() {
    double k = 1.0;
    int P = 0;
    if (!(std::cin >> k >> P)) {
        return 1;
    }

    std::vector<Plane> planes(P);
    for (int i = 0; i < P; ++i) {
        double a = 0.0;
        double b = 0.0;
        double c = 0.0;
        double d = 0.0;
        std::cin >> a >> b >> c >> d;
        double len = std::sqrt(a * a + b * b + c * c);
        planes[i] = {a / len, b / len, c / len, d / len};
    }

    int N = 0;
    std::cin >> N;
    if (N == 0) {
        std::printf("AUCUN\n");
        return 0;
    }

    int kept = 0;
    int culled = 0;
    int disappear = 0;

    for (int i = 1; i <= N; ++i) {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
        double sx = 0.0;
        double sy = 0.0;
        double sz = 0.0;
        double radius = 0.0;
        double half = 0.0;
        std::cin >> x >> y >> z >> sx >> sy >> sz >> radius >> half;

        double maxScale = std::max({std::fabs(sx), std::fabs(sy), std::fabs(sz)});
        double R = (radius / k) * maxScale;
        double t = half * std::sqrt(sx * sx + sy * sy + sz * sz);

        const char* verdict = "ELIMINE";
        if (!isOutside(planes, x, y, z, R)) {
            verdict = "GARDE";
            ++kept;
        } else if (!isOutside(planes, x, y, z, t)) {
            verdict = "DISPARAIT";
            ++disappear;
        } else {
            ++culled;
        }

        std::printf("%d %.3f %.3f %s\n", i, R, t, verdict);
    }

    std::printf("GARDES %d ELIMINES %d DISPARAISSENT %d\n", kept, culled, disappear);

    return 0;
}
