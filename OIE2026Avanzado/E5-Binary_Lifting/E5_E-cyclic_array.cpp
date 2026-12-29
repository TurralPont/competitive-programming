#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K;

  vector<int> x(N);
  for (int & n : x) cin >> n;

  vector<int> p(N);
  int r=0, sum=0;
  for (int l=0; l<N; ++l){
    while (r-l < N && sum + x[r % N] <= K){
      sum += x[r % N];
      ++r;
    }

    p[l] = r%N;
    sum -= x[l];
  }

  int start=0;
  for (int i=0; i<N; ++i){
    start = p[start];
  }

  int res = 1;
  int ix = p[start];
  while (ix != start){ 
    ++res;
    if (ix < p[ix]){
      if (ix < start && start < p[ix]) break;
    } else {
      if (start <= p[ix] || ix <= start) break;
    }

    ix = p[ix];
  }
  
  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}