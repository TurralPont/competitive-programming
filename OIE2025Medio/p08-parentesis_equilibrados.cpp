#include <iostream>
#include <string>
#include <stack>

using namespace std;

bool match(char a, char b) {
  if ((a=='[' && b==']') || (a=='(' && b==')') || (a=='{' && b=='}')) return true;
  return false;
}

bool solve() {
  string frase;
  getline(cin, frase);
  if (!cin) {
    return false;
  }
  bool correct = true;
  stack<char> parentesis;
  for (int i =0; i<frase.size();i++){
    char n = frase[i];
    if (n=='[' || n=='(' || n=='{'){
      parentesis.push(n);
    } else if (n=='}' || n==']' || n==')'){
      if (parentesis.empty()){
        correct = false;
      } else {
        correct = match(parentesis.top(), n);
        parentesis.pop();
      }
    }
    if (!correct) break;
  }
  if (!parentesis.empty()) correct = false;
  cout << (correct ? "YES" : "NO") << endl;
  return true;
}

int main() {
  while (solve());
  return 0;
}