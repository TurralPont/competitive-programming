#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

#define pii pair<int,int>

vector<int> piFunc(string & s, int N){
    vector<int> pi(N); pi[0] = 0;

    for (int i=1; i<N; ++i){
        int j = pi[i-1];
        while(j > 0 && s[i] != s[j]){
            j = pi[j-1];
        }
        if (s[i] == s[j]){
            j++;
        }
        pi[i] = j;
    }

    return pi;
}

void solve(){
    string str; cin >> str;
    int N = str.size();

    vector<int> pi = piFunc(str, N);

    vector<int> ans(N,0);
    for (int i=0; i<N; ++i){
        ans[pi[i]]++;
    }
    for (int i=N-1; i>0; --i){
        ans[pi[i-1]] += ans[i];
    }
    for (int i=0; i<N; ++i){
        ans[i]++;
    }

    vector<pii> res;
    res.push_back(pii(N, 1));

    int j=pi[N-1];
    while(j > 0){
        res.push_back(pii(j, ans[j]));
        j = pi[j-1];
    }

    int M = res.size();

    cout << M << '\n';
    for (int i=M-1; i>=0; --i){
        cout << res[i].first << ' ' << res[i].second << '\n';
    }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}