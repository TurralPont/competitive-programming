#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>

bool isPossible(int nMicro, int T, vector<pi> & personas){
  priority_queue<int, vector<int>, greater<int> > pq;
  for (int i=0; i<nMicro; ++i) pq.push(0);

  for (int i=0; i<personas.size(); ++i){
    int t = pq.top(); pq.pop();

    if (t <= personas[i].first){
      pq.push(personas[i].first + personas[i].second);
    } else {
      if (t - personas[i].first > T) return false;
      pq.push(t + personas[i].second);
    }
  }

  return true;
}

bool solve(){
  int N, T; cin >> N >> T;
  if (N==0) return false;

  vector<pi> personas(N);
  for (int i=0; i<N; ++i){
    int a, b; cin >> a >> b;
    personas[i] = pi(a, b);
  }
  
  int l = 0, r = N;
  int mid;
  while(l+1 < r){
    mid = (l+r) / 2;

    if (isPossible(mid, T, personas)){
      r = mid;
    } else {
      l = mid;
    }
  } 

  cout << r << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}