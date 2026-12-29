#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

#define int long long

// gries-misra moment????? cancel out 5s and 2s, then multiply everything MOD 10

int MAX = 1e6+10;

vector<int> primes;
vector<bool> isPrime;

void criba(int n) {
  isPrime = vector<bool>(n, true);
  primes = vector<int>();
  isPrime[0] = isPrime[1] = false;
  for (int i=2; i<n; ++i) {
      if (isPrime[i]) {
          primes.push_back(i);
          for (int h=2; h*i<n; ++h) isPrime[i*h] = 0;
      }
  }
}

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  int res = 1;

  int aux = 1;
  int ex2 = 0;
  while(aux * 2 <= N){
    ex2++;
    aux *= 2;
  }

  aux = 1;
  int ex5 = 0;
  while(aux * 5 <= N){
    ex5++;
    aux *= 5;
  }

  ex2 -= ex5;
  while(ex2--){
    res = (res * 2) % 10;
  }

  for (int i=1; i < (int)primes.size() && primes[i] <= N; ++i){
    if (primes[i] == 5) continue;

    aux = primes[i];
    res = (res * primes[i]) % 10;
    while(aux * primes[i] <= N){
      res = (res * primes[i]) % 10;
      aux *= primes[i];
    }
  }

  cout << res << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  criba(MAX);

  while(solve());
  return 0;
}