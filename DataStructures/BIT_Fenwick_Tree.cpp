#include <iostream>
#include <vector>

using namespace std;

struct BIT {
  int n;
  vector<int> tree;

  BIT(int size) : n(size), tree(size + 2, 0) {}

  void add(int i, int v) {
    while(i <= n){
      tree[i] += v;
      i += i & -i;
    }
  } 

  int sum(int i) {
    int res = 0;
    while(i > 0){
      res += tree[i];
      i -= i & -i;
    }

    return res;
  }

  int find_kth(int k) const { // how does ts even work??? (check later)
    int pos = 0;
    int bitMask = 1 << (31 - __builtin_clz(n)); 
    for (int step = bitMask; step > 0; step >>= 1) {
      int nxt = pos + step;
      if (nxt <= n && tree[nxt] < k) {
        pos = nxt;
        k -= tree[nxt];
      }
    }
    return pos + 1;
  }
};

int main(){
  return 0;
}