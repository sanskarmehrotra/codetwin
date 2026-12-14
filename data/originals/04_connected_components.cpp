#include<bits/stdc++.h>
using namespace std;
vector<int> adj[200005];
bool vis[200005];
void dfs(int u){
    vis[u]=true;
    for(int v:adj[u]) if(!vis[v]) dfs(v);
}
int main(){
    int n,m;cin>>n>>m;
    for(int i=0;i<m;i++){
        int a,b;cin>>a>>b;
        adj[a].push_back(b);adj[b].push_back(a);
    }
    int comps=0;
    for(int i=1;i<=n;i++){
        if(!vis[i]){comps++;dfs(i);}
    }
    cout<<comps<<"\n";
}
