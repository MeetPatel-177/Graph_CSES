/**
 *    author:  Meet
 *    created: 26.08.2026 19:03:36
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

ll bfs(ll s, ll e, vector<vector<ll>>& adj, vector<vector<ll>>& cap, vector<ll>& par) {
    //reset the par for each of the bfs
    fill(whole(par), -1);
    
    queue<pair<ll,ll>> q;
    q.push({s, INF});

    par[s] = -2; //source (mark as visited)

    while(!q.empty()) {
        auto [ver, flow] = q.front();
        q.pop();

        if(ver == e) return flow;

        for(ll child : adj[ver]) {
            if(par[child] == -1 && cap[ver][child] > 0) {
                par[child] = ver;
                ll newFlow = min(flow, cap[ver][child]);
                q.push({child, newFlow});
            }
        }
    }

    return 0;
}

void dfs(ll ver, vector<vector<ll>>& adj, vector<vector<ll>>& cap, vector<bool>& vis) {
    vis[ver] = true;

    for(ll child : adj[ver]) {
        if(vis[child]) continue;
        //we can reach to child from ver
        if(cap[ver][child] > 0) {
            dfs(child, adj, cap, vis);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n,m;
    cin >> n >> m;

    vector<vector<ll>> adj(n+1);
    vector<vector<ll>> cap(n+1, vector<ll>(n+1, 0));

    for(ll i=0; i<m; ++i) {
        ll u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        //two way street
        ++cap[u][v];
        ++cap[v][u];
    }

    //run the maximum flow algo (edmonds-karp algorithm) and finally the theorem says that max flow = min cut
    //for finding the cuts individually run a dfs on the final residual graph and find the nodes which are reachable from the source and then the graph is splitted in two components in one source is there and in other sink is there so now all the edges which are going from comp A to comp B should be removed to disconnect source and sink which is the minimum cut

    vector<ll> par(n+1);

    ll flow = 0;

    while(1) {
        ll newFlow = bfs(1, n, adj, cap, par);
        if(newFlow == 0) break;

        flow += newFlow;

        ll curr = n;
        while(curr != 1) {
            ll p = par[curr];
            cap[p][curr] -= newFlow;
            cap[curr][p] += newFlow;
            curr = p;
        }
    }

    //max flow is basically min cut
    cout << flow << "\n";
    //find the cuts using dfs or bfs
    vector<bool> vis(n+1, false);
    dfs(1, adj, cap, vis);

    for(ll ver=1; ver<=n; ++ver) {
        if(!vis[ver]) continue;

        for(ll child : adj[ver]) {
            //means ver is in first component and child is in second so this edge should be removed
            if(!vis[child]) {
                cout << ver << " " << child << "\n";
            }
        }
    }

    return 0;
}