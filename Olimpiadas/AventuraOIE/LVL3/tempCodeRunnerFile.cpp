#include <iostream>
#include <vector>
#include <random>

using namespace std;

int ask(int u, int v){
  cout << "? " << u << ' ' << v << endl;

  int res; cin >> res;
  return res;
}

// 

void solve(){
  int N; cin >> N;

  vector<int> res(N);

  vector<int> ord(N);
  for (int i=1; i<=N; ++i) ord[i-1] = i;

  mt19937 rng;
  shuffle(ord.begin(), ord.end(), rng);

  int u = ord[1], v = ord[2];
  int mn = ask(u,v);
  for (int i=3; i<=N; ++i){
    int w = ord[i];
    int mn2 = ask(w, v);

    if (mn2 == mn){
      res[v-1] = mn;
      v = w;

      mn = ask(u,v);
    } else if (mn2 < mn){
      res[i-1] = mn2;
    } else {
      res[u-1] = mn;
      u = w;

      mn = mn2;
    }
  }
  res[u-1] = res[v-1] = N-1;

  cout << '!';
  for (int n : res) cout << ' ' << n; 
  cout << endl;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}