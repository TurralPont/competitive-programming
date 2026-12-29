#include <iostream>
#include <vector>
#include <algorithm>
#include <deque>

using namespace std;

#define int long long

struct MinMax {
    deque<int> mns, mxs;

    MinMax() {}

    void insert(int x){
        while (!mns.empty() && x < mns.back()){
            mns.pop_back();
        }
        mns.push_back(x);

        while (!mxs.empty() && x > mxs.back()){
            mxs.pop_back();
        }
        mxs.push_back(x);
    }

    void erase(int x){
        if (mns.front() == x) mns.pop_front();
        if (mxs.front() == x) mxs.pop_front();
    }

    int getRange(){
        int mx = mxs.front(), mn = mns.front();
        return mx-mn;
    }
};

void solve(){
    int N, D; cin >> N >> D;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    MinMax Queen;
    Queen.insert(a[0]);
  
    int res=1;
    int l=0;
    for (int r=1; r<N; ++r){
        Queen.insert(a[r]);

        while (Queen.getRange() > D){ // l <= r will hold (D >= 0)
            Queen.erase(a[l]);
            ++l;
        }

        res = max(res, r-l+1);
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}