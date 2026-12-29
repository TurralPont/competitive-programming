#include <iostream> // buen problema por fin
#include <vector>

using namespace std;

#define int long long

vector<bool> visited;
vector<int> minPrice;
vector<vector<int> > mixing;

int DFS(int i){
  if (visited[i]) return minPrice[i];
  visited[i] = true;

  if (mixing[i].empty()) return minPrice[i];

  int price = 0;
  for (int p : mixing[i]){
    price += DFS(p);
  }

  return minPrice[i] = min(minPrice[i], price);
}

void solve(){
  int N, K; cin >> N >> K;
  visited.assign(N, false);
  minPrice.resize(N);
  mixing.assign(N, vector<int>());

  for (int & p : minPrice) cin >> p;

  for (int i=0; i<K; ++i){
    int pot; cin >> pot;
    minPrice[--pot] = 0;
  }

  for (int i=0; i<N; ++i){
    int M; cin >> M;
    for (int j=0; j<M; ++j){
      int p; cin >> p;
      mixing[i].push_back(--p);
    }
  }

  for (int i=0; i<N; ++i){
    cout << DFS(i) << ' ';
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}