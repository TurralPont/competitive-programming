#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <queue>

using namespace std;

#define pi pair<int, bool>

int MAX = 1e6+2;

void sieve(int max, vector<int> & minDiv, vector<int> & primes){
  for (int i=2; i<max; ++i){
    if (minDiv[i] == 1){
      minDiv[i] = i;
      primes.push_back(i);
    }

    for (int j=0; j < primes.size() && primes[j] <= i && primes[j] * i < max; ++j){
      minDiv[primes[j] * i] = primes[j];
    }
  }
}

int main(){
  int N, M; cin >> N >> M;
  vector<int> minDiv(MAX, 1);
  vector<int> primes;
  sieve(MAX, minDiv, primes);

  unordered_map<int, int> restL, restR;

  for (int i=0; i<N; ++i){
    int n, d; cin >> n >> d;

    while(n > 1){
      restL[minDiv[n]]++;
      n /= minDiv[n]; 
    }
    while(d > 1){
      restR[minDiv[d]]++;
      d /= minDiv[d];
    }
  }

  for (int i=0; i<M; ++i){
    int n, d; cin >> n >> d;

    while(n > 1){
      restR[minDiv[n]]++;
      n /= minDiv[n]; 
    }
    while(d > 1){
      restL[minDiv[d]]++;
      d /= minDiv[d];
    }
  }

  for (int n : primes){
    if (restR[n] != restL[n]){
      cout << "NO\n";
      return 0;
    }
  } 

  cout << "SI\n";
  return 0;
}