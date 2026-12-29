#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

int gcd(int a, int b){
  if (b == 0) return a;

  return gcd(b, a%b);
}

void solve(){
  int N; cin >> N;
  vector<int> A(N);
  for (int & x : A) cin >> x;

  vector<bool> yes(10001, false);
  vector<pi> a;
  for (int i=N-1; i>=0; --i){
    if (yes[A[i]]) continue;
    yes[A[i]] = true;

    a.push_back(pi(A[i], i+1));
  }

  int M = a.size();
  int res = -1;
  for (int i=0; i<M; ++i){
    for (int j=i; j<M; ++j){
      if (a[i].second + a[j].second > res && gcd(a[i].first, a[j].first) == 1){
        res = a[i].second + a[j].second;
      }
    }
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