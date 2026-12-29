#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

const int MAX = 1e6+1;
int cnt[MAX] = {};

int sumMEXes(vector<int> & a, int N, int M, int combs){
    int Na = a.size();

    int subCnt[Na+2] = {};
    for (int x : a){
        if (x < Na+2){
            subCnt[x]++;
        }
    };

    int ix=0;
    while (subCnt[ix]){
        ++ix;
    }
    int MEX1 = ix;
    ++ix;
    while (subCnt[ix]){
        ++ix;
    }
    int MEX2 = ix;

    int res = MEX1 * (combs - (N-1)*Na - (M-Na)); // a does not participate
    res += MEX2 * cnt[MEX1] + MEX1 * (M - cnt[MEX1] - Na); // someone gives to a

    int j=0;
    for (int i=0; i<MEX1; ++i){ // a gives away
        if (subCnt[i] == 1){
            res += i * (N-1);
            ++j;
        }
    }
    res += MEX1 * (Na-j) * (N-1);

    return res;
}

void solve(){
    int N; cin >> N;
    int M=0;

    vector<vector<int> > a(N);
    for (int i=0; i<N; ++i){
        int l; cin >> l;
        M+=l;

        for (int j=0; j<l; ++j){
            int x; cin >> x;
            cnt[x]++;
            a[i].push_back(x);
        }
    }


    int combs=0;
    for (int i=0; i<N; ++i){
        combs += (N-1) * a[i].size();
    }

    int res=0;
    for (vector<int> & subA : a){
        res += sumMEXes(subA, N, M, combs);
    }
    cout << res << '\n';

    for (vector<int> & v : a){
        for (int x : v){
            cnt[x]--;
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}