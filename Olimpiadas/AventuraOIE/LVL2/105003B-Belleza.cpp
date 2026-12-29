#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(){
  int N, K; cin >> N >> K;
  
  vector<int> sumas, restas;
  for (int i=0; i<N; ++i){
    int num; cin >> num;
    if (i%2==0) {
      sumas.push_back(num);
    } else {
      restas.push_back(num);
    }
  }

  if (N==2){
    if (K%2 != 0) std::swap(sumas[0], restas[0]);
    cout << sumas[0] - restas[0] << '\n';
    return;
  }

  sort(sumas.begin(), sumas.end());
  sort(restas.rbegin(), restas.rend());

  for (int i=0; i<K && i<N/2; ++i){
    if (restas[i] < sumas[i]) break;
    std::swap(restas[i], sumas[i]);
  }

  long long total = 0;
  for (int n : sumas) total += n;
  for (int n : restas) total -= n;

  cout << total << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}