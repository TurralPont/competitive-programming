#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>
#define pii pair<int,pi>

struct fenwick_tree {
  int N;
  vector<int> BIT;

  fenwick_tree(int sz) : N(sz), BIT(sz, 0) {}

  void add(int pos, int val){
    for (int i=pos; i<N; i = i | (i+1)){
      BIT[i] += val;
    }
  }

  int pref_sum(int pos){
    int res=0;
    for (int i=pos; i >= 0; i = (i & (i+1))-1){
      res += BIT[i];
    }
    return res;
  }

  int sum(int a, int b){
    return pref_sum(b) - (a > 0 ? pref_sum(a-1) : 0);
  }
};  


void solve(){
  int N, Q; cin >> N >> Q;

  vector<pi> sortX(N);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    sortX[i] = pi(x, i);
  }
  sort(sortX.begin(), sortX.end());

  vector<int> arr(N);
  int actID=-1;
  for (int i=0; i<N; ++i){
    if (i == 0 || sortX[i].first != sortX[i-1].first){
      ++actID;
    }

    arr[sortX[i].second] = actID;
  }

  vector<pi> queriesSort;
  for (int i=0; i<Q; ++i){
    int a, b; cin >> a >> b;
    --a; --b;

    queriesSort.push_back(pi(a, i));
    queriesSort.push_back(pi(b, -i-1));
  }
  sort(queriesSort.begin(), queriesSort.end());
  
  vector<pi> quers(Q);
  actID = -1;
  for (int i=0; i<2*Q; ++i){
    if (i == 0 || queriesSort[i].first != queriesSort[i-1].first){
      ++actID;
    }
    
    if(queriesSort[i].second < 0){
      quers[-(queriesSort[i].second+1)].second = queriesSort[i].first;
    } else {
      quers[queriesSort[i].second].first = queriesSort[i].first;
    }
  }
  
  vector<vector<pi> > queries(N+1);
  for (int i=0; i<Q; ++i){
    int a = quers[i].first, b = quers[i].second;
    
    queries[b].push_back(pi(a,i));
  }

  fenwick_tree FT(N+1);

  vector<int> lastApp(N+1, -1);
  vector<int> res(Q);
  for (int i=0; i<N; ++i){
    int x = arr[i];

    if (lastApp[x] != -1){
      FT.add(lastApp[x], -1);
    } 

    lastApp[x] = i;
    FT.add(i, +1);

    for (pi par : queries[i]){
      int ind = par.second;
      int a = par.first;

      res[ind] = FT.sum(a, i);
    }
  }

  for (int n : res) cout << n << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}

/*
3 1
1 2 1
3 3
*/