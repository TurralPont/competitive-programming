#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

#define pi pair<int,int>

#define vi vector<int>
#define vvi vector<vi>
#define vvvi vector<vvi>
#define vvvvi vector<vvvi>
#define vvvvvi vector<vvvvi>

const int INF = 1e9;

unordered_map<char, pi> posKey;
const int keyN=3, keyM=11;

void init(){
  char keyboard[keyN][keyM] = {
    {'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '\''},
    {'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ';', '?'},
    {'Z', 'X', 'C', 'V', 'B', 'N', 'M', ',', '.', ':', '!'}
  };

  for (int i=0; i<keyN; ++i){
    for (int j=0; j<keyM; ++j){
      posKey[keyboard[i][j]] = pi(i,j);
    }
  }
}

void solve(){
  string s;
  char c; cin >> c;
  while (c != '-') {
    s.push_back(c);
    cin >> c;
  }
  int N = s.size();
  
  vvvvvi dp(N+1, vvvvi(keyN, vvvi(keyM, vvi(keyN, vi(keyM, 0))))); // i, x0, y0, x1, y1
  for (int i=N-1; i>=0; --i){
    for (int x1=0; x1 < keyN; ++x1){
      for (int y1=0; y1 < keyM; ++y1){
        for (int x2=0; x2 < keyN; ++x2){
          for (int y2=0; y2 < keyM; ++y2){
            pi pos = posKey[s[i]];
            int x0 = pos.first, y0 = pos.second;

            int & dpAct = dp[i][x1][y1][x2][y2];
            dpAct = INF;

            int dx0 = abs(x1 - x0), dy0 = abs(y1 - y0);
            for (int x3=0; x3 < keyN; ++x3){
              for (int y3=0; y3 < keyM; ++y3){
                int dx1 = abs(x2-x3), dy1 = abs(y2-y3);
                if (dx1 + dy1 > dx0 + dy0) continue;

                dpAct = min(dpAct, dp[i+1][x0][y0][x3][y3] + dx0 + dy0);
              }
            }

            dx0 = abs(x2 - x0), dy0 = abs(y2 - y0);
            for (int x3=0; x3 < keyN; ++x3){
              for (int y3=0; y3 < keyM; ++y3){
                int dx1 = abs(x1-x3), dy1 = abs(y1-y3);
                if (dx1 + dy1 > dx0 + dy0) continue;

                dpAct = min(dpAct, dp[i+1][x3][y3][x0][y0] + dx0 + dy0);
              }
            }
          }
        }
      }
    }
  }

  cout << dp[0][posKey['F'].first][posKey['F'].second][posKey['J'].first][posKey['J'].second] << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  init();

  int T; cin >> T;
  while(T--) solve();
  return 0;
}