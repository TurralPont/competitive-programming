#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N, K; cin >> N >> K;
  K *= 2;

  vector<int> a(N*2);
  for (int & x : a) cin >> x;

  vector<int> ap(N+1, 0);
  for (int i=0; i<N; ++i) ap[a[i]]++;

  vector<int> v0, v1, v2; // 0 -> se cancelan en la segunda; 1 -> aparecen en ambos arr; 2 -> se cancelan en la primera
  // a XOR a = 0; a XOR 0 = a
  for (int i=1; i<=N; ++i){
    int x = ap[i];

    if (x == 0){
      v0.push_back(i);
    } else if (x == 1){
      v1.push_back(i);
    } else {
      v2.push_back(i);
    }
  }

  int siz = 0;
  for (int n : v2) {
    if (siz >= K) break;

    cout << n << ' ' << n << ' ';
    siz+=2;
  }
  for (int n : v1) {
    if (siz >= K) break;

    cout << n << ' ';
    ++siz;
  }
  cout << '\n';

  siz = 0;
  for (int n : v0) {
    if (siz >= K) break;

    cout << n << ' ' << n << ' ';
    siz += 2;
  }
  for (int n : v1) {
    if (siz >= K) break;

    cout << n << ' ';
    ++siz;
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}