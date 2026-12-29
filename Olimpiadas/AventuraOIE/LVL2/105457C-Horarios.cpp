#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

vector<int> dp;
vector<pi> acts;

int maxHours(int i){
  if (i >= (int)dp.size()) return 0;
  else if (dp[i] != -1) return dp[i];

  vector<pi>::iterator next = lower_bound(acts.begin()+i+1, acts.end(), pi(acts[i].second,0));

  if (next == acts.end()) return dp[i] = max(maxHours(i+1), 1);

  int ni = next - acts.begin();
  return dp[i] = max(maxHours(ni) + 1, maxHours(i+1));
}

bool solve(){
  int N, M; cin >> N >> M;
  if (!cin) return false;

  if (N==0){
    cout << "0\n";
    return true;
  }

  dp.assign(N, -1); // it was greedy but if it works it works
  acts.assign(N, pi(0,0));

  for (int i=0; i<N; ++i){
    int a, b; cin >> a >> b;
    acts[i] = pi(a,b);
  }
  sort(acts.begin(), acts.end());

  cout << maxHours(0) << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}