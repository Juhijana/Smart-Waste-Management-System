#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

class LRUCache {
    int cap;
    list<int> dq;
    unordered_map<int, list<int>::iterator> mp;

public:
    LRUCache(int c) { cap = c; }

    void access(int x) {
        if(mp.find(x) == mp.end()) {
            if(dq.size() == cap) {
                int last = dq.back();
                dq.pop_back();
                mp.erase(last);
            }
        } else {
            dq.erase(mp[x]);
        }

        dq.push_front(x);
        mp[x] = dq.begin();
    }

    void display() {
        cout << "LRU:";
        for(auto x : dq)
            cout << " " << x;
    }
};

int main() {
    LRUCache cache(3);
    cache.access(1);
    cache.access(2);
    cache.access(3);
    cache.access(1);
    cache.access(4);
    cache.display();
    return 0;
}