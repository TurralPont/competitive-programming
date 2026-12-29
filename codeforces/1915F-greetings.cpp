#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

#define int long long
#define pi pair<int,int>

struct Fenwick_Tree {
  int N;
  vector<int> BIT;

  Fenwick_Tree(int _size) : N(_size), BIT(_size, 0) {}

  void add(int i){
    while(i < N){
      BIT[i]++;

      i = (i | (i+1));
    }
  }

  int get(int i){
    int res = 0;
    while(i > 0){
      res += BIT[i];

      i = (i & (i+1)) - 1;
    }

    return res;
  }
};

void solve(){
  int N; cin >> N;

  vector<pi> people(N);
  for (pi & par : people) cin >> par.second >> par.first;
  sort(people.begin(), people.end());

  vector<int> a(N);
  for (int i=0; i<N; ++i) a[i] = people[i].second;
  sort(a.rbegin(), a.rend());

  map<int,int> idA;
  for (int i=0; i<N; ++i){
    idA[a[i]] = i;
  }

  Fenwick_Tree FT(N);

  int res = 0;
  for (int i=0; i<N; ++i){
    int a_i = people[i].second;

    int id = idA[a_i];
    res += FT.get(id);
    FT.add(id);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}