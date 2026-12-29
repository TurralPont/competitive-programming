#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 1e9;

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<pi> ord(N);
  for (int i=0; i<N; ++i){
    ord[i] = pi(a[i], i);
  }
  sort(ord.rbegin(), ord.rend());

  vector<pi> groups;

  int ix = N-1;
  int j=0;
  while (ix >= 0 && j < N){
    int n = ord[j].first;
    int pos = ord[j].second;

    if (pos > ix) {
      ++j; 
      continue;
    }

    int mn = INF;
    while(ix >= pos){
      mn = min(mn, a[ix]);
      --ix;
    }

    groups.push_back(pi(n, mn));
    ++j;
  }

  int M = groups.size();
  vector<int> dp(M); dp[0] = groups[0].first;
  vector<pi> mins; mins.push_back(pi(groups[0].second, dp[0]));

  for (int i=1; i<M; ++i){ // I could've just stored one group with the lower min but i don't really mind
    int mx = groups[i].first;
    int mn = groups[i].second;

    int pos = lower_bound(mins.begin(), mins.end(), pi(mx, -1), greater<pi>()) - mins.begin();
    int res = (pos >= mins.size() ? mx : mins[pos].second);
    dp[i] = res;

    if (mins.back().first > mn) mins.push_back(pi(mn, dp[i]));
  }

  j=0;
  for (int i=M-1; i>=0; --i){
    //cout << '\n' << i << ": " << groups[i].first << ' ' << groups[i].second << '\n';

    int mx = (i == 0 ? -1 : groups[i-1].first);
    while(a[j] != mx && j < N){
      cout << dp[i] << ' ';
      ++j;
    }
  }
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}