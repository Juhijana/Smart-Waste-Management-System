#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

struct Bin {
    int id;
    int level;
};

int main() {

    vector<Bin> bins;

    ifstream file("bins.txt");
    int id, level;

    while(file >> id >> level) {
        bins.push_back({id, level});
    }

    // 🔥 SORT BY LEVEL (HIGH FIRST)
    sort(bins.begin(), bins.end(), [](Bin a, Bin b) {
        return a.level > b.level;
    });

    // PRINT ROUTE
    cout << "Route: ";
    for(int i=0;i<bins.size();i++) {
        cout << bins[i].id;
        if(i != bins.size()-1) cout << " ";
    }

    return 0;
}