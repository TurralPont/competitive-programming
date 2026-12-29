#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;

#define pi pair<int, bool>

int MAX = 1e6+2;

void sieve(int max, vector<int> & minDiv){
  vector<int> primes;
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
  sieve(MAX, minDiv);

  unordered_map<int, int> restL, restR;
  priority_queue<pi> pq;

  for (int i=0; i<N; ++i){
    int n, d; cin >> n >> d;
    restL[n]++; restR[d]++;
    if (restL[n]==1) pq.push(pi(n, true)); 
    if (restR[d]==1) pq.push(pi(d, false));
  }

  for (int i=0; i<M; ++i){
    int n, d; cin >> n >> d;
    restR[n]++; restL[d]++;
    if (restR[n]==1) pq.push(pi(n, false)); 
    if (restL[d]==1) pq.push(pi(d, true));
  }

  while(!pq.empty()){
    int numTop = pq.top().first;
    bool type = pq.top().second;
    pq.pop();

    if (numTop <= 1) continue;

    if (minDiv[numTop] == numTop){
      if (type){
        if (restR[numTop] == restL[numTop]){
          restR[numTop] = 0;
          restL[numTop] = 0;
          continue;
        } else {
          cout << "NO\n";
          return 0;
        }
      } else {
        if (restL[numTop] == restL[numTop]){
          restL[numTop] = 0;
          restR[numTop] = 0;
          continue;
        } else {
          cout << "NO\n";
          return 0;
        }
      }
    }

    pq.push(pi(minDiv[numTop], type));
    pq.push(pi(numTop / minDiv[numTop], type));

    if (type){
      restL[minDiv[numTop]]+= restL[numTop];
      restL[numTop / minDiv[numTop]]+= restL[numTop];

      restL[numTop]=0;
    } else {
      restR[minDiv[numTop]]+= restR[numTop];
      restR[numTop / minDiv[numTop]]+= restR[numTop];

      restR[numTop]=0;
    }
  }

  cout << "SI\n";
  return 0;
}