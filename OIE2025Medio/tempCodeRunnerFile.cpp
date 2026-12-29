#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int MAX = 1e18+10;

vector<int> primes;

void criba(){
  vector<bool> isPrime(MAX+1, true);

  for (int i=2; i<MAX; ++i){
    if (isPrime[i]){
      primes.push_back(i);
      for (int j= i+i; j<MAX; j+=i){
        isPrime[j] = false;
      }
    }
  }
}


bool solve(){
  int L, R; cin >> L >> R;
  if (!cin) return false;

  int mx = -1, mn = 1e18;
  int pX=-1, pN=-1;
  int start = lower_bound(primes.begin(), primes.end(), L) - primes.begin();
  for (int i=start+1; i < primes.size() && primes[i] <= R; ++i){
    int dif = primes[i] - primes[i-1];

    if (dif > mx){
      mx = dif;
      pX = i-1;
    }

    if (dif < mn){
      mn = dif;
      pN = i-1;
    }
  }

  if (pX == -1 || pN == -1){
    cout << "No hay\n";
    return true;
  }

  cout << primes[pN] << ' ' << primes[pN+1] << ' ' << primes[pX] << ' ' << primes[pX+1] << '\n';
  return true;
}

signed main(){
  cout << "gyhuvf"
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  criba();

  while(solve());
  return 0;
}