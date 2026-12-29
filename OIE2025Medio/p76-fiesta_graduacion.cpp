#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

#define pi pair<int,int>

void rebuild(int i, int j, vector<vector<pi> > & next, vector<string> & name, vector<int> & A, vector<int> & B, bool first){
  if (next[i][j] == pi(-1,-1)) return;

  if (next[i][j] == pi(-2, -2)){
    rebuild(i+1, j+1, next, name, A, B, first);
    return;
  }

  if (!first) cout << ' ' ; 
  if (next[i][j].first == i+1){
    cout << name[A[i]];
  } else {
    cout << name[B[j]];
  } 

  rebuild(next[i][j].first, next[i][j].second, next, name, A, B, false);
}

bool solve(){
  string lineA, lineB;
  getline(cin, lineA);
  if (!cin) return false;
  getline(cin, lineB);

  int ACT_ID=0;
  vector<string> names;
  map<string, int> ids;
  vector<int> A, B;

  string prev;
  for (char c : lineA){
    if (c== ' '){
      if (ids.count(prev)){
        A.push_back(ids[prev]);
      } else {
        ids[prev] = ACT_ID;
        names.push_back(prev);
        A.push_back(ACT_ID);
        ++ACT_ID;
      }
      prev.clear();
    } else {
      prev.push_back(c);
    }
  }
  if (!prev.empty()){
    if (ids.count(prev)){
      A.push_back(ids[prev]);
    } else {
      ids[prev] = ACT_ID;
      names.push_back(prev);
      A.push_back(ACT_ID);
      ++ACT_ID;
    }
    prev.clear();
  }

  for (char c : lineB){
    if (c == ' '){
      if (ids.count(prev)){
        B.push_back(ids[prev]);
      } else {
        ids[prev] = ACT_ID;
        names.push_back(prev);
        B.push_back(ACT_ID);
        ++ACT_ID;
      }
      prev.clear();
    } else {
      prev.push_back(c);
    }
  }
  if (!prev.empty()){
    if (ids.count(prev)){
      B.push_back(ids[prev]);
    } else {
      ids[prev] = ACT_ID;
      names.push_back(prev);
      B.push_back(ACT_ID);
      ++ACT_ID;
    }
    prev.clear();
  } // input end 

  int N = A.size(), M = B.size();
  vector<vector<int> > dp(N+1, vector<int>(M+1, 0));
  vector<vector<pi> > next(N+1, vector<pi>(M+1, pi(-1,-1)));

  for (int i=N-1; i>=0; --i){
    for (int j=M-1; j>=0; --j){
      int nextA=i, nextB=j;

      while(nextA < N && A[nextA] != B[j]) ++nextA;
      while(nextB < M && B[nextB] != A[i]) ++nextB;

      int res = 0;
      if (nextA < N){
        res = max(res, dp[nextA+1][j+1] + 1);
        next[i][j] = pi(nextA+1, j+1);
      } 
      if (nextB < M && dp[i+1][nextB+1] + 1 > res){
        res = dp[i+1][nextB+1] + 1;
        next[i][j] = pi(i+1, nextB+1);
      }

      if (dp[i+1][j+1] > res){
        dp[i][j] = dp[i+1][j+1];
        next[i][j] = pi(-2,-2);
      } else {
        dp[i][j] = res;

        if (res == 0) next[i][j] = pi(-1,-1);
      }
    }
  }

  rebuild(0, 0, next, names, A, B, true);
  cout << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}