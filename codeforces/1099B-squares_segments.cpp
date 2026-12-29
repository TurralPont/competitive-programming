#include <iostream>

using namespace std;

int MAX = 31623; // 10^(9/2) = 10^(4.5) = 10^4 * 10^(0.5) = 10^4 * sqrt(10) = 31623
// MAX^2 = 1e9 (aprox.), 1e9 = MAX N
// evitamos long long int

void solve(){
  int N; cin >> N;
  
  int l=0, r=MAX; 
  int mid;
  while(l+1<r){
    mid = (l+r) / 2;

    if (mid*mid >= N){
      r = mid;
    } else {
      l = mid;
    }
  }
  int sq = r; // podriamos usar sqrt(n) pero es mas lento (sq = sqrt(N); sq += sq*sq != N;)

  cout << 2*sq - (sq*sq - N)/sq << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}