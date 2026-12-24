#include <algorithm>
#include <iostream>
#include <vector>

struct Material {
    long long shader;
    long long t0;
    long long t1;
    long long t2;
};

struct DrawObj {
    int mat;
    long long mesh;
    long long depth;
    int visible;
};

struct Stats {
    long long draws;
    long long asked;
    long long emitted;
};

static Stats simulate(const std::vector<Material>& mats, std::vector<DrawObj> objs) {
    std::stable_sort(objs.begin(), objs.end(), [](const DrawObj& a, const DrawObj& b) {
        if (a.mat != b.mat) {
            return a.mat < b.mat;
        }
        return a.depth < b.depth;
    });

    long long draws = static_cast<long long>(objs.size());
    long long asked = 1 + 5 * draws;
    long long emitted = 0;

    long long curShader = -1;
    long long curT0 = -1;
    long long curT1 = -1;
    long long curT2 = -1;
    long long curMesh = -1;

    for (const DrawObj& o : objs) {
        const Material& m = mats[o.mat];
        if (m.shader != curShader) {
            curShader = m.shader;
            ++emitted;
        }
        if (m.t0 != curT0) {
            curT0 = m.t0;
            ++emitted;
        }
        if (m.t1 != curT1) {
            curT1 = m.t1;
            ++emitted;
        }
        if (m.t2 != curT2) {
            curT2 = m.t2;
            ++emitted;
        }
        if (o.mesh != curMesh) {
            curMesh = o.mesh;
            ++emitted;
        }
    }

    return {draws, asked, emitted};
}

int main() {
    int M = 0;
    if (!(std::cin >> M)) {
        return 1;
    }

    std::vector<Material> mats(M);
    for (int i = 0; i < M; ++i) {
        std::cin >> mats[i].shader >> mats[i].t0 >> mats[i].t1 >> mats[i].t2;
    }

    int O = 0;
    std::cin >> O;

    std::vector<DrawObj> allObjs(O);
    std::vector<DrawObj> visObjs;
    for (int i = 0; i < O; ++i) {
        std::cin >> allObjs[i].mat >> allObjs[i].mesh >> allObjs[i].depth >> allObjs[i].visible;
        if (allObjs[i].visible == 1) {
            visObjs.push_back(allObjs[i]);
        }
    }

    Stats sans = simulate(mats, allObjs);
    Stats avec = simulate(mats, visObjs);

    std::cout << "SANS DESSINS " << sans.draws
              << " DEMANDEES " << sans.asked
              << " EMISES " << sans.emitted << '\n';
    std::cout << "AVEC DESSINS " << avec.draws
              << " DEMANDEES " << avec.asked
              << " EMISES " << avec.emitted << '\n';
    std::cout << "GAIN DESSINS " << (sans.draws - avec.draws)
              << " DEMANDEES " << (sans.asked - avec.asked)
              << " EMISES " << (sans.emitted - avec.emitted) << '\n';

    return 0;
}
