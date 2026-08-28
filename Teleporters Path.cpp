/**
 *    author:  Meet
 *    created: 25.08.2026 23:43:06
**/
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
template <typename T>
using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;
// order_of_key(k) : no. of elements < k
// *find_by_order(i) : value at index i (0-based)

#define ll long long int
const ll INF = 4e18;
const ll M = 1e9 + 7;
//const ll M = 998244353;
#define PI acos(-1)

#define whole(x) (x).begin(), (x).end()

#define yes cout << "YES\n"
#define no cout << "NO\n"

void dfs(ll ver, vector<vector<pair<ll,ll>>>& adj, vector<bool>& vis, vector<ll>& circuit) {
    while(!adj[ver].empty()) {
        auto [child, id] = adj[ver].back();
        adj[ver].pop_back();

        if(vis[id]) continue;
        vis[id] = true;
        dfs(child, adj, vis, circuit);
    }
    //push after whole ver is processed
    circuit.push_back(ver);
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n,m;
    cin >> n >> m;

    vector<vector<pair<ll,ll>>> adj(n+1);
    vector<ll> indeg(n+1, 0), outdeg(n+1, 0);

    for(ll i=1; i<=m; ++i) {
        ll u,v;
        cin >> u >> v;

        adj[u].push_back({v, i}); //directed edge
        ++outdeg[u];
        ++indeg[v];
    }

    adj[0].push_back({1, m+1}); //from 0 to 1 (to increase its indeg)
    ++outdeg[0];
    ++indeg[1];
    adj[n].push_back({0, m+2}); //from n to 0 (to increase its outdeg)
    ++outdeg[n];
    ++indeg[0];

    //now we have built complete graph now we need to check whether eulerian circuit exists or not (for directed graph -> indeg should be equal to outdeg)

    bool poss = true;
    for(ll node=0; node<=n; ++node) {
        if(indeg[node] != outdeg[node]) {
            poss = false;
            break;
        }
    }

    if(!poss) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vector<bool> vis(m + 5, false);
    vector<ll> circuit;

    dfs(0, adj, vis, circuit);

    for(ll id=1; id<=m+2; ++id) {
        if(!vis[id]) {
            poss = false;
            break;
        }
    }

    if(!poss) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    reverse(whole(circuit));

    ll sz = circuit.size();

    //we added 0 as an artificial node to satisfy the condition of eulerian circuit because the heirholzer's algo runs for only circuits not for paths so after finding circuit first and last will be 0 so remove that and print other things
    
    for(ll i=1; i<sz-1; ++i) cout << circuit[i] << " ";
    cout << "\n";
    return 0;
}