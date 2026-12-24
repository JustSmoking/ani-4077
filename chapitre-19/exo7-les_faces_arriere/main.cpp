#include <iostream>
#include <string>

struct Vec3i {
    long long x;
    long long y;
    long long z;
};

int main() {
    Vec3i d{};
    std::string mode;
    int N = 0;
    if (!(std::cin >> d.x >> d.y >> d.z >> mode >> N)) {
        return 1;
    }

    long long totalKept = 0;
    int noShadow = 0;

    for (int i = 0; i < N; ++i) {
        std::string name;
        int T = 0;
        std::cin >> name >> T;

        long long frontCount = 0;
        long long backCount = 0;
        long long edgeCount = 0;

        for (int t = 0; t < T; ++t) {
            Vec3i A{};
            Vec3i B{};
            Vec3i C{};
            std::cin >> A.x >> A.y >> A.z >> B.x >> B.y >> B.z >> C.x >> C.y >> C.z;

            Vec3i u = {B.x - A.x, B.y - A.y, B.z - A.z};
            Vec3i v = {C.x - A.x, C.y - A.y, C.z - A.z};
            Vec3i n = {
                u.y * v.z - u.z * v.y,
                u.z * v.x - u.x * v.z,
                u.x * v.y - u.y * v.x
            };

            long long s = -(n.x * d.x + n.y * d.y + n.z * d.z);
            if (s > 0) {
                ++frontCount;
            } else if (s < 0) {
                ++backCount;
            } else {
                ++edgeCount;
            }
        }

        long long kept = 0;
        if (mode == "ARRIERE") {
            kept = frontCount;
        } else if (mode == "AVANT") {
            kept = backCount;
        } else {
            kept = frontCount + backCount;
        }

        bool hasShadow = (kept > 0);
        if (!hasShadow) {
            ++noShadow;
        }
        totalKept += kept;

        std::cout << name
                  << " AVANT " << frontCount
                  << " ARRIERE " << backCount
                  << " PROFIL " << edgeCount
                  << " GARDEES " << kept
                  << " OMBRE " << (hasShadow ? "OUI" : "NON") << '\n';
    }

    std::cout << "TOTAL GARDEES " << totalKept << " SANS OMBRE " << noShadow << '\n';

    return 0;
}
