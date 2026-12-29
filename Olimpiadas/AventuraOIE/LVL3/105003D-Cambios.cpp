#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std; 

#define pi pair<int,int> 

const int INF = 1e9; 

struct UFDS {
  int numSets;
  vector<int> p;

  UFDS(int N) : numSets(N), p(N, -1) {}

  int find(int i){
    return (i >= numSets || p[i] < 0 ? i : p[i] = find(p[i]));
  }

  void mark(int i){
    p[i] = i+1;
  }
};

void solve(){
  int N; cin >> N; // <= 10^5

  vector<int> A(N), B(N), C(N);
  for (int & x : A) cin >> x;
  for (int & x : B) cin >> x;
  for (int & x : C) cin >> x;
  sort(C.begin(), C.end());

  priority_queue<pi> pqAB; 
  for (int i=0; i<N; ++i){
    int a = A[i], b = B[i];

    int ixA = lower_bound(C.begin(), C.end(), a) - C.begin();
    int ixB = lower_bound(C.begin(), C.end(), b) - C.begin();
    
    pqAB.push(pi(ixB, ixA));
  }

  UFDS picked(N);

  int res = 0;
  while(!pqAB.empty()){
    pi top = pqAB.top(); pqAB.pop();
    
    int i = picked.find(top.second);

    if (i < N){
      picked.mark(i);
      continue;
    }
    
    if (top.second == INF){
      cout << "-1\n";
      return;
    }

    ++res;
    pqAB.push(pi(INF, top.first));
  }

  cout << res << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}