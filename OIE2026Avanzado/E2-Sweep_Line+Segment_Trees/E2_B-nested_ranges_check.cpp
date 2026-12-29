#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

#define pi pair<int,int>

int log2_ceil(int n){
  return 31 - __builtin_clz(n) + (__builtin_popcount(n) != 1);
}

inline int L(int node){
  return 2*node;
}

inline int R(int node){
  return 2*node + 1;
}

struct segment_tree {
  int numElements, N;
  vector<int> st;

  segment_tree(int sz) : numElements(sz) {
    N = (1 << log2_ceil(numElements));

    st.assign(2*N, 0);
  }

  void update(int pos, int val){
    pos = pos+N;

    for (int i=pos; i>=1; i/=2){
      st[i] += val;
    }
  }

  int query(int node, int l, int r, int a, int b){
    if (b < l || r < a) return 0;

    if (a <= l && r <= b) {
      return st[node];
    }

    int m = (l+r)/2;
    int res=0;
    if (a <= m){
      res += query(L(node), l, m, a, b);
    } 
    if (b >= m+1){
      res += query(R(node), m+1, r, a, b);
    }

    return res;
  }

  int query(int a, int b){
    if (b < 0) return 0;

    return query(1, 0, N-1, a, b);
  }
};


void solve(){
  int N; cin >> N;

  vector<pi> sortRanges;
  vector<pi> ranges(N);
  for (int i=0; i<N; ++i){
    int a, b; cin >> a >> b;

    ranges[i] = pi(a,b);
    sortRanges.push_back(pi(a, i));
    sortRanges.push_back(pi(b, i));
  }

  sort(sortRanges.begin(), sortRanges.end());
  int id=-1;
  for (int i=0; i<2*N; ++i){
    if (i == 0 || sortRanges[i].first != sortRanges[i-1].first){
      ++id;
    }

    int pos = sortRanges[i].second;
    if (sortRanges[i].first == ranges[pos].first){
      ranges[pos].first = id;
    } else {
      ranges[pos].second = id;
    }
  }

  int sz = 2*N;

  vector<vector<int> > starts(sz), ends(sz);
  for (int i=0; i<N; ++i){
    starts[ranges[i].first].push_back(i);
    ends[ranges[i].second].push_back(i);
  }

  segment_tree ST(sz);
  vector<int> contained(N,0), contains(N,0);

  int started=0;
  vector<int> startsBefore(N);
  for (int i=0; i<sz; ++i){
    for (int n : starts[i]){
      startsBefore[n] = started;
    }

    started += starts[i].size();
    ST.update(i, starts[i].size());

    for (int n : ends[i]){
      contained[n] = ST.query(0, ranges[n].first)-1;
    }

    for (int n : ends[i]){
      ST.update(ranges[n].first, -1);
    }

    for (int n : ends[i]){
      contains[n] = started - startsBefore[n] - ST.query(ranges[n].first, ranges[n].second) - 1;
    }
  }

  for (int n : contains) cout << (n ? '1' : '0') << ' ';
  cout << '\n';
  for (int n : contained) cout << (n ? '1' : '0') << ' ';
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}