/**
 *    author:  Meet
 *    created: 26.08.2026 23:01:07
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
    fill(whole(par), -1);
    par[s] = -2;

    queue<pair<ll,ll>> q;
    q.push({s, INF});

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

bool dfs(ll ver, ll n, vector<vector<ll>>& adj, vector<vector<ll>>& cap, vector<vector<ll>>& ori_cap, vector<ll>& path) {
    path.push_back(ver);

    if(ver == n) return true;

    for(ll child : adj[ver]) {
        //means something is flowed through ver -> child
        if(ori_cap[ver][child] - cap[ver][child] > 0) {
            //consume 1 unit of capacity used
            ++cap[ver][child];
            if(dfs(child, n, adj, cap, ori_cap, path)) return true;
            //backtrack
            --cap[ver][child];
        }
    }

    path.pop_back();
    return false;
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
        ++cap[u][v]; //teleporters can be parallel and i can use all of them on different days so ++ 
        adj[u].push_back(v);
        adj[v].push_back(u); //we add it with 0 capacity
    }

    //we need it to track how much units are still remaining in every edge after the flow algorithm has been run (here we can have both edges like u to v and v to u so just using cap wouldn't be enough as it can give us some of the ambiguity formed due to this both type of edges)
    vector<vector<ll>> ori_cap = cap;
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

    //no of days i can survive
    cout << flow << "\n";

    //now extract paths one by one using units consumed (each unit should be consumed at most once)
    //extract flow number of paths
    for(ll i=0; i<flow; ++i) {
        vector<ll> path;

        dfs(1, n, adj, cap, ori_cap, path);

        cout << path.size() << "\n";
        for(ll ver : path) cout << ver << " ";
        cout << "\n";
    }

    return 0;
}