#include <iostream>
#include <vector>

using namespace std;

struct UFDS {
  int numSets;
  vector<int> p;

  UFDS(int N) : p(N+1, -1), numSets(N) {}

  int find(int i){
    return (p[i] < 0 ? i : p[i] = find(p[i]));
  }

  bool related(int i, int j){
    return find(i) == find(j);
  }

  void merge(int i, int j){
    int x = find(i), y = find(j);

    if (x == y) return;
    numSets--;

    if (p[x] < p[y]) swap(x, y);
    
    p[y] += p[x];
    p[x] = y;
  }
};