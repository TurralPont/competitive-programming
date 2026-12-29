#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>
#define pii pair<int, pi>

const int INF = 1e9;

void solve(){
  int A, B, C, N; cin >> A >> B >> C >> N;
  int espacios[3] = {A, B, C};

  vector<vector<int> > tiempo(A+1, vector<int>(B+1, INF)); // ac, bc; c = a - bc - ac
  tiempo[A][0] = 0;

  priority_queue<pii, vector<pii>, greater<pii> > pq;
  pq.push(pii(0, pi(A, 0)));

  int minTime = INF;

  while(!pq.empty()){
    pii topPq = pq.top(); pq.pop();
    int coste = topPq.first;
    int a = topPq.second.first, b = topPq.second.second;

    if (tiempo[a][b] < coste) continue;

    int c = A - a - b;
  
    if (a == N || b==N || c == N) minTime = min(coste, minTime);
    
    for (int i=0; i<3; ++i){ // desde i hasta j
      for (int j=0; j<3; ++j){
        int cants[3] = {a,b,c};
        if (j==i || cants[j] == espacios[j] || cants[i] == 0) continue;
        
        int pasado; 
        if (cants[i] > espacios[j] - cants[j]){
          pasado = espacios[j] - cants[j];
          cants[i] -= pasado;
          cants[j] = espacios[j];
        } else {
          pasado = cants[i];
          cants[j] += cants[i];
          cants[i] = 0;
        }

        if (tiempo[cants[0]][cants[1]] > coste + pasado){
          tiempo[cants[0]][cants[1]] = coste + pasado;
          pq.push(pii(coste+pasado, pi(cants[0], cants[1])));
        }
      }
    }
  }

  if (minTime == INF) cout << "BOOM\n";
  else cout << minTime << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}