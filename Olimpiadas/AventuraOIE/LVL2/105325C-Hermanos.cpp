#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N; cin >> N;

  vector<pi> fichas(N);
  for (int i=0; i<N; ++i){
    int p, h; cin >> p >> h;
    fichas[i] = pi(p,h);
  }

  int mx = fichas[0].first + fichas[0].second;  // if the second fails, we use the first and viceversa
  int sc = mx;
  for (int i=1; i<N; ++i){
    int p = fichas[i].first, h = fichas[i].second;

    if (sc <= p) break;

    if (i == N-1){
      cout << "Cesc\n";
      return;
    }

    int nw = fichas[i].first + fichas[i].second;
    if (nw >= mx){
      sc = mx;
      mx = nw;
    } else if (nw > sc){
      sc = nw;
    }
  }

  mx = fichas[0].first + fichas[0].second; // we dont wrry about a second one
  for (int i=1; i<N; ++i){
    int p = fichas[i].first, h = fichas[i].second;
    if (mx <= p){ // our best didnt work
      cout << "Pep\n";
      return;
    }

    mx = max(p+h, mx);
  }

  cout << "Ivet\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}