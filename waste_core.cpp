#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
using namespace std;

struct Bin {
    int id;
    int level;
    int added;    // ✅ NEW
    int removed;  // ✅ NEW
};

vector<Bin> bins;

// LOAD FROM FILE
void load() {
    bins.clear();
    ifstream file("bins.txt");

    int id, level;
    while(file >> id >> level) {
        bins.push_back({id, level, 0, 0}); // ✅ initialize
    }
}

// SAVE TO FILE
void save() {
    ofstream file("bins.txt");
    for(auto &b : bins) {
        file << b.id << " " << b.level << endl;
    }
}

// PRINT JSON
void printBins() {
    cout << "[";
    for(int i=0;i<bins.size();i++) {
        cout << "{";
        cout << "\"id\":" << bins[i].id << ",";
        cout << "\"level\":" << bins[i].level << ",";
        cout << "\"added\":" << bins[i].added << ",";
        cout << "\"removed\":" << bins[i].removed;
        cout << "}";

        if(i != bins.size()-1) cout << ",";
    }
    cout << "]";
}

int main(int argc, char* argv[]) {

    srand(time(0));
    load();

    // 🔥 HANDLE COMMANDS
    if(argc > 1) {
        string cmd = argv[1];

        if(cmd == "add") {
            int id = bins.size() + 1;
            bins.push_back({id, rand()%100, 0, 0});
        }
        else if(cmd == "remove") {
            if(!bins.empty()) bins.pop_back();
        }
        else if(cmd == "reset") {
            bins.clear();
            for(int i=1;i<=5;i++) {
                bins.push_back({i, rand()%100, 0, 0});
            }
        }

        save(); // save after command
    }

    // 🔥 SIMULATE ADD/REMOVE
    for(auto &b : bins) {
        int change = rand()%20 - 10;  // -10 to +10

        if(change > 0) {
            b.added = change;
            b.removed = 0;
        } else {
            b.added = 0;
            b.removed = -change;
        }

        b.level += change;

        if(b.level < 0) b.level = 0;
        if(b.level > 100) b.level = 100;
    }

    printBins();
}