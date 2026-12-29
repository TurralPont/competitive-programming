#include <iostream>
#include <queue>
#include <deque>

using namespace std;

#define int long long

const int INF = 3e18;

bool solve(){
    int N, K; cin >> N >> K;
    if (N==0) return false;

    int sum=0, mn=INF;
    queue<int> days;
    deque<int> mins;
    for (int i=0; i<K; ++i){
        int x; cin >> x;
        sum += x;
        days.push(x);
        mn = min(mn, x);

        while(!mins.empty() && mins.back() > mn) mins.pop_back();
        mins.push_back(x);
    }

    int res=sum, resMin=mn, pos=K-1;
    for (int i=K; i<N; ++i) {
        int x; cin >> x;
        int old=days.front();
        sum -= old; days.pop();
        sum += x; days.push(x);

        if (mins.front() == old){
            mins.pop_front();
        }
        while(!mins.empty() && mins.back() > x) mins.pop_back();
        mins.push_back(x);

        mn = mins.front();

        if (mn < resMin || (mn == resMin && sum < res)){
            res = sum;
            resMin = mn;
            pos = i;
        }
    }
   
    cout << pos-K+2 << ' ' << res << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}