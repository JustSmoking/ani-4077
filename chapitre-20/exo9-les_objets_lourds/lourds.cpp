#include <iostream>
#include <string>

int main() {
    long long drawPrice = 0;
    long long triPrice = 0;
    int n = 0;
    if (!(std::cin >> drawPrice >> triPrice >> n)) {
        return 1;
    }

    long long totalSans = 0;
    long long totalAvec = 0;
    long long totalGain = 0;

    for (int i = 0; i < n; ++i) {
        std::string name;
        std::string kind;
        std::cin >> name >> kind;

        long long triangles = 0;
        if (kind == "CUBE") {
            triangles = 12;
        } else {
            long long m = 0;
            long long p = 0;
            std::cin >> m >> p;
            triangles = 2LL * m * p;
        }

        long long total = 0;
        long long visible = 0;
        std::cin >> total >> visible;

        long long perDraw = drawPrice + triangles * triPrice;
        long long triShare = (triangles * triPrice * 100LL) / perDraw;
        long long sans = total * perDraw;
        long long avec = visible * perDraw;
        long long gain = sans - avec;

        totalSans += sans;
        totalAvec += avec;
        totalGain += gain;

        std::cout << name
                  << " TRIANGLES " << triangles
                  << " PAR-DESSIN " << perDraw
                  << " PART-TRIANGLES " << triShare
                  << " SANS " << sans
                  << " AVEC " << avec
                  << " GAIN " << gain << '\n';
    }

    std::cout << "IMAGE SANS " << totalSans
              << " AVEC " << totalAvec
              << " GAIN " << totalGain << '\n';

    return 0;
}
