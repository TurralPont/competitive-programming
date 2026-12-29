#include <iostream>
#include <string>

using namespace std;

void enc(){
  string m; cin >> m;

  cout << m << '0' << m << '0' << m << '\n';
}

void dec(){
  string m; cin >> m;

  int s = (m.size()-2) / 3;
  int q1 = s, q2 = 2*s+1;

  if (m[q1] == '1' && m[q2] == '1'){
    for (int i=q1+1; i<q2; ++i){
      cout << (m[i] == '0' ? '1' : '0');
    }
  } else if (m[q1] == '1'){
    for (int i=q2+1; i<m.size(); ++i){
      cout << m[i];
    }
  } else if (m[q2] == '1'){
    for (int i=0; i<q1; ++i){
      cout << m[i];
    }
  } else {
    for (int i=0; i<q1; ++i){
      if (m[i] == m[q1+i+1]){
        cout << m[i];
      } else {
        cout << m[q2+i+1];
      }
    }
  }

  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  string str; cin >> str;
  if (str == "ENC") enc();
  else dec();

  return 0;
}