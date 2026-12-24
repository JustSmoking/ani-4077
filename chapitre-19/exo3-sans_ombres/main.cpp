#include <iostream>
#include <string>

int main() {
    int A = 0;
    int C = 0;
    int S = 0;
    int M = 0;
    int N = 0;
    if (!(std::cin >> A >> C >> S >> M >> N)) {
        return 1;
    }

    bool shadowPass = (A == 1 && C == 1 && S == 1);
    int passes = shadowPass ? 2 : 1;

    int submitted = 0;
    int refused = 0;
    int shadowDraws = 0;
    int screenDraws = 0;
    int unknownMat = 0;
    int ghosts = 0;

    for (int i = 0; i < N; ++i) {
        std::string space;
        int mesh = 0;
        int mat = 0;
        std::cin >> space >> mesh >> mat;

        if (mesh == 0 || mat == -1) {
            ++refused;
            continue;
        }

        ++submitted;

        bool drawnShadow = shadowPass && (space == "MONDE");
        if (drawnShadow) {
            ++shadowDraws;
        }

        bool drawnScreen = (mat >= 0 && mat < M);
        if (drawnScreen) {
            ++screenDraws;
        } else {
            ++unknownMat;
        }

        if (drawnShadow && !drawnScreen) {
            ++ghosts;
        }
    }

    std::cout << "SOUMIS " << submitted << " REFUSES " << refused << '\n';
    std::cout << "PASSES " << passes << '\n';
    std::cout << "DESSINS OMBRE " << shadowDraws << '\n';
    std::cout << "DESSINS ECRAN " << screenDraws << " INCONNUS " << unknownMat << '\n';
    std::cout << "FANTOMES " << ghosts << '\n';

    return 0;
}
