#include <cmath>
#include <cstdio>
#include <iostream>

struct Vec3 {
    double x;
    double y;
    double z;
};

static Vec3 cross(Vec3 a, Vec3 b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

static double dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static double length(Vec3 a) {
    return std::sqrt(dot(a, a));
}

int main() {
    Vec3 dIn{};
    double e = 0.0;
    double P = 0.0;
    int N = 0;
    if (!(std::cin >> dIn.x >> dIn.y >> dIn.z >> e >> P >> N)) {
        return 1;
    }

    double lenD = length(dIn);
    Vec3 D = {0.0, -1.0, 0.0};
    if (lenD > 0.000001) {
        D = {dIn.x / lenD, dIn.y / lenD, dIn.z / lenD};
    }

    Vec3 O = {-D.x * P / 2.0, -D.y * P / 2.0, -D.z * P / 2.0};
    Vec3 H = (std::fabs(D.y) > 0.99) ? Vec3{0.0, 0.0, 1.0} : Vec3{0.0, 1.0, 0.0};

    Vec3 Rraw = cross(D, H);
    double lenR = length(Rraw);
    Vec3 R = {Rraw.x / lenR, Rraw.y / lenR, Rraw.z / lenR};
    Vec3 U = cross(R, D);

    int countIn = 0;
    int countOut = 0;
    int countClip = 0;

    for (int k = 0; k < N; ++k) {
        Vec3 Q{};
        std::cin >> Q.x >> Q.y >> Q.z;

        Vec3 V = {Q.x - O.x, Q.y - O.y, Q.z - O.z};
        double px = (dot(R, V) / e) * 0.5 + 0.5;
        double py = (dot(U, V) / e) * 0.5 + 0.5;
        double pz = (dot(D, V) - 0.1) / (P - 0.1);

        const char* verdict = "DANS";
        if (pz > 1.0 || px < 0.0 || px > 1.0 || py < 0.0 || py > 1.0) {
            verdict = "HORS";
            ++countOut;
        } else if (pz < 0.0) {
            verdict = "COUPE";
            ++countClip;
        } else {
            ++countIn;
        }

        std::printf("%d X %.4f Y %.4f Z %.4f %s\n", k, px, py, pz, verdict);
    }

    std::printf("DANS %d HORS %d COUPE %d\n", countIn, countOut, countClip);

    return 0;
}
