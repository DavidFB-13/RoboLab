#include <bits/stdc++.h>
using namespace std;

struct casilla{
  int lados[4];
  bool visit = false;
};
using vv = vector<vector<casilla>>;

void dfs(int node, vv& lab, int lnode){
  lab[node].visit = true;

  for(auto& x : lab[node]){
    if(!lab[x].visit){
      dfs(x, lab, node);
    }
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vv lab;
  
  return 0;
}
