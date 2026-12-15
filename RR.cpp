#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define yes cout << "YES" << '\n'
#define no cout << "NO" << '\n'
#define nl '\n'
#define pb push_back
#define pf push_front
using ll = long long;
using vi = vector<int>;
using li = list<int>;

template <typename T> using  pbds = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int proc;cin>>proc;
    int pid[proc],  at[proc], bt[proc], finished[proc]={0}, ct[proc],tat[proc],wt[proc],rt[proc];
    for(int i=0;i<proc;i++){
        pid[i]=i+1;
        cout<<"P"<<pid[i]<<" arrival time: ";cin>>at[i];
        cout<<"P"<<pid[i]<<" burst time: ";cin>>bt[i];
        rt[i]=bt[i];
    }

    int tq;
    cout<<"Enter Time quantum: ";
    cin>>tq;

    double totalTAT=0, totalCT=0, totalWT=0;
    int done = 0;
    
    int time = 0;
    int next = 0;

    queue<int> q;

    while(done != proc){

        while(next < proc && at[next] <= time){
            q.push(next);
            next++;
        }

        if(q.empty()){
            time++;
            continue;
        }

        int best = q.front();
        q.pop();

        int exec = min(tq, rt[best]);

        rt[best] -= exec;
        time += exec;

        while(next < proc && at[next] <= time){
            q.push(next);
            next++;
        }

        if(rt[best] == 0){
            ct[best] = time;
            tat[best] = ct[best] - at[best];
            wt[best] = tat[best] - bt[best];

            totalCT += ct[best];
            totalTAT += tat[best];
            totalWT += wt[best];

            finished[best] = 1;
            done++;
        }
        else{
            q.push(best);
        }
    }

    cout<<"Process || tAT || tBT || tCT || tTAT || tWT "<<endl;
    for(int i=0;i<proc;i++){
        cout<<"P"<<pid[i]<<" t"<<at[i]<<" t"<<bt[i]<<" t"<<ct[i]<<" t"<<tat[i]<<" t"<<wt[i]<<nl;
    }
    cout<<"Average tTAT: "<<totalTAT/proc<<nl<<"Average tWT :"<<totalWT/proc<<nl;
    return 0;
}