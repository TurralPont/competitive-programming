#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int N; cin >> N; 
  if (!cin) return false;

  vector<vector<int> > pilas(N);

  int mejor = 1e9, posMinVec = -1, posMinStack = -1;
  for (int i=0; i<N; ++i){
    int K; cin >> K;
    for (int j=0; j<K; ++j){
      int n; cin >> n;
      if (n < mejor){
        mejor = n;
        posMinVec = i;
        posMinStack = K - j;
      }
      pilas[i].push_back(n);
    }
  }

  int bloqueador = -1;
  for (int i=pilas[posMinVec].size()-1; i>=0 && pilas[posMinVec][i] != mejor; --i){
    bloqueador = max(bloqueador, pilas[posMinVec][i]);
  }
  
  int total = posMinStack;

  for (int i=0; i<N; ++i){
    if (i==posMinVec) continue;

    for (int j=pilas[i].size()-1; j>=0; --j){
      if (pilas[i][j] < bloqueador){
        total++;
      } else {
        break;
      }
    }
  }

  cout << total << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}