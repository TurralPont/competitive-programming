#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
  int N; cin >> N;

  vector<pi> primes;
  int d =0;
  while(N % 2 == 0){
    d++;
    N/=2;
  }
  if (d) primes.push_back(pi(d, 2));

  for (int i=3; i*i <=N; i+=2){
    int act=0;

    while(N%i==0){
      act++;
      N/=i;
    } 

    if (act) primes.push_back(pi(act, i));
  }
  if (N>1) primes.push_back(pi(1,N));

  sort(primes.rbegin(), primes.rend());

  int res=0, product=1;
  int prev = -1;
  for (pi par : primes){
    int base = par.second, exp = par.first;

    if (exp != prev && prev != -1){
      res+=product * (prev - exp);
    } 

    product*=base;
    prev = exp;
  }
  res+=product*prev;

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}