#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

#define int long long

#define vi vector<int>
#define vii vector<vi>
#define viii vector<vii>

const int INF = 3e18;

void solve(){
  int N, L, K; cin >> N >> L >> K;

  vector<int> coords(N);
  for (int & x : coords) cin >> x;

  unordered_map<int,int> idSpeed;
  vector<int> speedById;

  vector<int> speeds(N);
  int id=0;
  for (int i=0; i<N; ++i){
    int s; cin >> s;
    speeds[i] = s;

    if (!idSpeed.count(s)){
      idSpeed[s] = id++;
      speedById.push_back(s);
    } 
  }
  int V = id;

  coords.push_back(L);
  vii dpNext(V, vi(K+1, 0)), dpActual(V, vi(K+1));

  for (int i=N-1; i>=0; --i){
    for (int j=0; j<V; ++j){
      for (int k=0; k<=K; ++k){
        int actV = speeds[i];
        int idV = idSpeed[actV];

        int op1 = dpNext[idV][k] + (coords[i+1] - coords[i]) * actV;

        if (k == 0){
          dpActual[j][k] = op1;

          continue;
        }

        int op2 = dpNext[j][k-1] + (coords[i+1] - coords[i]) * speedById[j];
        dpActual[j][k] = min(op1, op2);
      }
    }
    
    swap(dpActual, dpNext);
  }

  cout << dpNext[0][K] << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}