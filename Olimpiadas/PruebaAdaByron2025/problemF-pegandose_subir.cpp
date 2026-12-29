#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>

// vas al ultimo todos esos a tras del todo

using namespace std;

bool solve(){
  long long N; cin >> N;
  if (N==0) return false;

  vector<long long> personas(N);
  unordered_map<long long, long long> cantidad;
  for (long long i = 0; i<N; ++i){
    long long x; cin >> x;
    personas[N-i-1] = x;
    cantidad[x]++;
  }

  long long index = 0, total = 0;
  set<long long> hechos;

  for (long long i=0; i<N; ++i){
    long long actual = personas[i];
    if (hechos.count(actual)) continue;

    long long cant = cantidad[actual];

    total += (index - i) * cant;
    hechos.insert(actual);
    index += cant;
  }
  
  cout << total << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}