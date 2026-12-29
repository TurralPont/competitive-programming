#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

int gcd(int a, int b){
  if (b==0) return a;

  return gcd(b, a%b);
}

int lcm(int a, int b){
  return a * (b / gcd(a,b));
}

bool comp(pi a, pi b){
  int l = lcm(a.second, b.second);
  return (a.first * (l / a.second)) < (b.first * (l / b.second));
}

bool solve(){
  int N, M; cin >> N >> M;
  if (N==0 && M==0) return false;

  vector<int> a(N), b(M);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;

  vector<pi> pares(N*M);
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      pares[M*i+j] = pi(a[i], b[j]);
    }
  }
  sort(pares.begin(), pares.end(), comp);

  cout << pares[0].first << '-' << pares[0].second;
  for (int i=1; i<N*M; ++i){
    cout << ' ' << pares[i].first << '-' << pares[i].second;
  }
  cout << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}