/**
 *    author:  Meet
 *    created: 26.08.2026 17:47:26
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

ll bfs(ll s, ll e, vector<unordered_set<ll>>& adj, vector<vector<ll>>& cap, vector<ll>& par) {
    fill(whole(par), -1);

    par[s] = 0; //mark it as visited

    queue<pair<ll,ll>> q;
    q.push({s, INF});

    while(!q.empty()) {
        auto [ver, flow] = q.front();
        q.pop();

        if(ver == e) return flow;
        
        for(ll child : adj[ver]) {
            //try to take the edge only when the capacity is greater than 0 otherwise it is of no use as it will not increase anything in flow
            if(par[child] == -1 && cap[ver][child] > 0) {
                par[child] = ver;
                ll newFlow = min(flow, cap[ver][child]);
                q.push({child, newFlow});
            }
        }
    }

    return 0;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n,m;
    cin >> n >> m;

    vector<unordered_set<ll>> adj(n+1);
    vector<vector<ll>> cap(n+1, vector<ll>(n+1, 0));

    for(ll i=0; i<m; ++i) {
        ll u,v,c;
        cin >> u >> v >> c;
        //why += because there can be many parallel connections from u to v so effective capacity of u to v would be sum of all of the capacities
        cap[u][v] += c; //forward edge are initially the cap allowed
        adj[u].insert(v);
        adj[v].insert(u);
    }

    ll flow = 0;

    //fork fulkerson (start with empty flow and gradually try to increase the flow whenever possible)
    //we can perform dfs but that is very random and would take much more complexity
    //rather we will use edmonds-karp algo which says perform bfs means always take the smallest path possible which has positive flow
    //flow is nothing but minimum across all the edges choosen that is also called bottlenack because we cannot flow more than it through that path

    vector<ll> par(n+1);
    
    //run until we can still get some more flow 
    while(1) {
        ll newFlow = bfs(1, n, adj, cap, par);
        //means there is no further flow possible
        if(newFlow == 0) break;
        //increase the overall flow 
        flow += newFlow;

        //backtrack to the path which is the shortest path found with bfs and update the residual graph (reverse edge += and forward edge -=) 
        ll curr = n;
        while(curr != 1) {
            ll p = par[curr];
            cap[p][curr] -= newFlow; //forward edge so newFlow is consumed so now the remaining would be -= newFlow
            cap[curr][p] += newFlow; //allow the reverse edge to undo the flow upto whatever flow is used for the edge
            curr = p;
        }
    }

    //the reverse edges are the main concept which allow us to find the best flow otherwise sometimes we can just choose the most dangerous path and it would give me lesser flow but with the help of the reverse edges we are allowed to undo later the things which we have done already that gives us flexibility

    cout << flow << "\n";
    return 0;
}