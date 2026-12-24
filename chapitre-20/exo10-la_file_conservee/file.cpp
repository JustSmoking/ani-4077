#include <iostream>
#include <vector>

struct Entry {
    int id;
    long long key;
};

struct SortStats {
    long long moves;
    long long comps;
};

static SortStats insertionSort(std::vector<Entry>& arr) {
    long long moves = 0;
    long long comps = 0;
    int n = static_cast<int>(arr.size());

    for (int i = 1; i < n; ++i) {
        Entry cur = arr[i];
        int j = i - 1;
        while (j >= 0) {
            ++comps;
            if (arr[j].key > cur.key) {
                arr[j + 1] = arr[j];
                ++moves;
                --j;
            } else {
                break;
            }
        }
        arr[j + 1] = cur;
    }

    return {moves, comps};
}

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 1;
    }

    std::vector<long long> keys1(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> keys1[i];
    }

    std::vector<long long> keys2(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> keys2[i];
    }

    std::vector<Entry> frame1(N);
    std::vector<Entry> frame2Rebuilt(N);
    for (int i = 0; i < N; ++i) {
        frame1[i] = {i, keys1[i]};
        frame2Rebuilt[i] = {i, keys2[i]};
    }

    SortStats s1 = insertionSort(frame1);
    SortStats s2r = insertionSort(frame2Rebuilt);

    std::vector<Entry> frame2Kept(N);
    for (int i = 0; i < N; ++i) {
        int objId = frame1[i].id;
        frame2Kept[i] = {objId, keys2[objId]};
    }
    SortStats s2k = insertionSort(frame2Kept);

    long long worst = static_cast<long long>(N) * static_cast<long long>(N - 1) / 2;

    std::cout << "IMAGE 1 RECONSTRUITE DEPLACEMENTS " << s1.moves
              << " COMPARAISONS " << s1.comps << '\n';
    std::cout << "IMAGE 2 RECONSTRUITE DEPLACEMENTS " << s2r.moves
              << " COMPARAISONS " << s2r.comps << '\n';
    std::cout << "IMAGE 2 CONSERVEE DEPLACEMENTS " << s2k.moves
              << " COMPARAISONS " << s2k.comps << '\n';
    std::cout << "PIRE " << worst << '\n';

    return 0;
}
