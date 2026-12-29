#include <iostream>
#include <string>
#include <map>

using namespace std;

#define pi pair<int,int>

const int lexico[7] = {'X','V','M','L','I','D','C'};
map<char, int> vals;

bool solve(){
  string N; cin >> N;
  if (N=="ZZZ") return false;

  int prev=-1;
  int a = vals[N[0]], b = vals[N[1]], c = vals[N[2]];
  if (a==0 || b == 0 || c == 0){
    cout << "NO\n";
    return true;
  }

  if (a <= b && b <= c || a >= b && b>=c){
    cout << "SI\n";
    return true;
  }

  
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  vals['I'] = 1;
  vals['V'] = 2;
  vals['X'] = 3;
  vals['L'] = 4;
  vals['C'] = 5;
  vals['D'] = 6;
  vals['M'] = 7;

  while(solve());
  return 0;
}