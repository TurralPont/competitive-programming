#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N; cin >> N;

  vector<pi> start(N), end(N);
  for (int i=0; i<N; ++i){
    int a, b; cin >> a >> b;
    start[i] = pi(a, i);
    end[i] = pi(b, i);
  }

  sort(start.begin(), start.end());
  sort(end.begin(), end.end());

  int res = 0;
  set<int> available;
  vector<int> assigned(N);

  int iS=0, iE=0;
  while (iS < N) {
    while(end[iE].first < start[iS].first){
      int room = assigned[end[iE].second];
      available.insert(room);

      ++iE;
    }

    if (available.empty()){
      assigned[start[iS].second] = ++res;
    } else {
      assigned[start[iS].second] = *available.begin();
      available.erase(available.begin());
    }

    ++iS;
  }
  
  cout << res << '\n';
  for (int n : assigned) cout << n << ' ';
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T = 1;
  while(T--) solve();
  return 0;
}