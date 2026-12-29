#include <iostream>
#include <vector>
#include <string>
#include <set>

using namespace std;

// brute force + low constraints = bad problem

void solve(){
  int N, K; cin >> N >> K;

  vector<string> cards(N);
  set<string> cardsSet;

  for (int i=0; i<N; ++i){
    string str; cin >> str;

    cards[i] = str;
    cardsSet.insert(str);
  }

  int res=0;
  for (int i=0; i<N; ++i){
    for (int j=i+1; j<N; ++j){
      string a = cards[i], b = cards[j];

      string c;
      for (int k=0; k<K; ++k){
        if (a[k] == b[k]){
          c += a[k];
        } else {
          c += ('S' + 'E' + 'T') - a[k] - b[k];
        }
      }

      if (cardsSet.count(c)){
        ++res;
      }
    }
  }

  cout << res / 3 << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}