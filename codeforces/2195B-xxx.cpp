#include <iostream>
#include <vector>

using namespace std;

#define int long long

int eraseTwo(int num){
  while(num % 2 == 0){
    num /= 2;
  }
  return num;
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  for (int i=1; i<=N; ++i){
	int n = a[i-1];

	if (eraseTwo(i) != eraseTwo(n)){
		cout << "NO\n";
		return;
	}
  }

  cout << "YES\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}