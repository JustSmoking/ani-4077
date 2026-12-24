#include <array>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

using Mat3 = std::array<std::array<double, 3>, 3>;

struct Node {
    int parent;
    Mat3 local;
    Mat3 world;
};

static Mat3 zeroMat() {
    return {{{{0.0, 0.0, 0.0}}, {{0.0, 0.0, 0.0}}, {{0.0, 0.0, 0.0}}}};
}

static Mat3 mulMat(const Mat3& A, const Mat3& B) {
    Mat3 R = zeroMat();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double sum = 0.0;
            for (int k = 0; k < 3; ++k) {
                sum += A[i][k] * B[k][j];
            }
            R[i][j] = sum;
        }
    }
    return R;
}

static double cleanZero(double v) {
    if (std::fabs(v) < 0.0005) {
        return 0.0;
    }
    return v;
}

int main() {
    std::string mode;
    int N = 0;
    if (!(std::cin >> mode >> N)) {
        return 1;
    }

    double pi = std::acos(-1.0);
    std::vector<Node> nodes;
    int refused = 0;

    for (int k = 1; k <= N; ++k) {
        int parent = -1;
        double x = 0.0;
        double z = 0.0;
        double angleDeg = 0.0;
        std::cin >> parent >> x >> z >> angleDeg;

        int acceptedCount = static_cast<int>(nodes.size());
        if (mode == "VERIFIE" && parent >= acceptedCount) {
            std::printf("REFUSE %d PARENT %d\n", k, parent);
            ++refused;
            continue;
        }

        double rad = angleDeg * pi / 180.0;
        double c = std::cos(rad);
        double s = std::sin(rad);
        Mat3 local = {{{{c, s, x}}, {{-s, c, z}}, {{0.0, 0.0, 1.0}}}};
        nodes.push_back({parent, local, zeroMat()});
    }

    int accepted = static_cast<int>(nodes.size());
    for (int i = 0; i < accepted; ++i) {
        if (nodes[i].parent == -1) {
            nodes[i].world = nodes[i].local;
        } else {
            nodes[i].world = mulMat(nodes[nodes[i].parent].world, nodes[i].local);
        }
    }

    for (int i = 0; i < accepted; ++i) {
        if (std::fabs(nodes[i].world[2][2]) < 1e-12) {
            std::printf("%d NUL\n", i);
        } else {
            double wx = cleanZero(nodes[i].world[0][2]);
            double wz = cleanZero(nodes[i].world[1][2]);
            std::printf("%d %.3f %.3f\n", i, wx, wz);
        }
    }

    std::printf("ACCEPTES %d REFUSES %d\n", accepted, refused);

    return 0;
}
