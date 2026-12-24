#include <iostream>
#include <string>
#include <vector>

struct Plane {
    double a;
    double b;
    double c;
    double d;
};

struct Node {
    int parent;
    std::string type;
    double x;
    double y;
    double z;
    double r;
};

static bool isOutside(const std::vector<Plane>& planes, const Node& n) {
    for (const Plane& p : planes) {
        if (p.a * n.x + p.b * n.y + p.c * n.z + p.d < -n.r) {
            return true;
        }
    }
    return false;
}

int main() {
    int P = 0;
    if (!(std::cin >> P)) {
        return 1;
    }

    std::vector<Plane> planes(P);
    for (int i = 0; i < P; ++i) {
        std::cin >> planes[i].a >> planes[i].b >> planes[i].c >> planes[i].d;
    }

    int N = 0;
    std::cin >> N;

    std::vector<Node> nodes(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> nodes[i].parent >> nodes[i].type
                 >> nodes[i].x >> nodes[i].y >> nodes[i].z >> nodes[i].r;
    }

    int flatTests = 0;
    int flatVisible = 0;
    for (const Node& n : nodes) {
        if (n.type == "OBJET") {
            ++flatTests;
            if (!isOutside(planes, n)) {
                ++flatVisible;
            }
        }
    }

    std::vector<bool> cut(N, false);
    int hierTests = 0;
    int hierVisible = 0;
    int spared = 0;

    for (int i = 0; i < N; ++i) {
        const Node& n = nodes[i];
        if (n.parent != -1 && cut[n.parent]) {
            cut[i] = true;
            if (n.type == "OBJET") {
                ++spared;
            }
            continue;
        }

        if (n.type == "GROUPE") {
            ++hierTests;
            if (isOutside(planes, n)) {
                cut[i] = true;
            }
        } else if (n.type == "OBJET") {
            ++hierTests;
            if (!isOutside(planes, n)) {
                ++hierVisible;
            }
        }
    }

    std::cout << "PLAT TESTS " << flatTests << " VISIBLES " << flatVisible << '\n';
    std::cout << "HIERARCHIQUE TESTS " << hierTests
              << " VISIBLES " << hierVisible
              << " EPARGNES " << spared << '\n';
    std::cout << "ECONOMIE " << (flatTests - hierTests) << '\n';

    return 0;
}
