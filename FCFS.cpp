
#include <bits/stdc++.h>
using namespace std;

#define yes cout << "YES" << '\n'
#define no cout << "NO" << '\n'
#define nl '\n'
#define pb push_back
#define pf push_front
using ll = long long;
using vi = vector<int>;
using li = list<int>;

int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    int proc;cin>>proc;
    int pid[proc],  at[proc], bt[proc], ct[proc],tat[proc],wt[proc];
    for(int i=0;i<proc;i++){
        pid[i]=i+1;
        cout<<"P"<<pid[i]<<" arrival time: ";cin>>at[i];
        cout<<"P"<<pid[i]<<" burst time: ";cin>>bt[i];
    }
    for(int i=0;i<proc;i++){
        int min =i;
        for(int j=i+1;j<proc;j++){
            if(at[j]<at[min])
                min=j;
        }
        swap(pid[i],pid[min]);
        swap(at[i],at[min]);
        swap(bt[i],bt[min]);
    }
    int time=0; float total_tat=0, total_wt=0;
    for(int i=0;i<proc;i++){
        if(time<at[i])
            time = at[i];
        time += bt[i];
        ct[i] = time;
        tat[i] = ct[i]-at[i];
        wt[i] = tat[i]-bt[i];

        total_tat+=tat[i];
        total_wt+=wt[i];
    }
    cout<<"Process || tAT || tBT || tCT || tTAT || tWT "<<endl;
    for(int i=0;i<proc;i++){
        cout<<"P"<<pid[i]<<" t"<<at[i]<<" t"<<bt[i]<<" t"<<ct[i]<<" t"<<tat[i]<<" t"<<wt[i]<<nl;
    }
    cout<<"Average tTAT: "<<total_tat/proc<<nl<<"Average tWT :"<<total_wt/proc<<nl;
    return 0;
}