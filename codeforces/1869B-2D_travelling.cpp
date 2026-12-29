#include <iostream>
#include <vector>

using namespace std; // like barcelona distances

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

int dist(pi a, pi b){
  return abs(a.first - b.first) + abs(a.second - b.second);
}

void solve(){
  int N, K, A, B; cin >> N >> K >> A >> B; // minimo ir directo o cojer major cities
  --A; --B;

  vector<pi> a(N);
  for (pi & x : a) cin >> x.first >> x.second;

  int directo = dist(a[A], a[B]);
  int pri=INF, sec=INF;

  for (int i=0; i<K; ++i){
    pri = min(pri, dist(a[A], a[i]));
    sec = min(sec, dist(a[B], a[i]));
  }

  cout << min(directo, pri + sec) << '\n'; // si A o B es major da igual porque sera 0
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}