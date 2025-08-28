#include <iostream>
using namespace std;

int arr[200000+5];
int uniq[200000+5];
int seg[800000];
int lazy[800000];
int final_heights[800000]; 



int ep=0;
int maxi(int a,int b){
    if(a>b){
        return a;
    }
    return b;
}

// Binary search to find index of target in uniq array
int find_idx(int target, int u_sz) {
    int left = 0, right = u_sz - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (uniq[mid] == target) {
            return mid;
        } else if (uniq[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1; 
}


void mergeSort(int arr[], int l, int r) {
    if (l >= r) return;
    int m = (l + r) >> 1;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    int i = l, j = m + 1, k = 0;
    int tmp[r-l+1];
    while (i <= m && j <= r) {
        if (arr[i] <= arr[j]) tmp[k++] = arr[i++];
        else tmp[k++] = arr[j++];
    }
    while (i <= m) tmp[k++] = arr[i++];
    while (j <= r) tmp[k++] = arr[j++];
    for (int t = l; t <= r; ++t) arr[t] = tmp[t-l];
}


void rangeUpdate(int node, int start, int end, int l, int r, int height){

    if(lazy[node]!=0){
        seg[node] =maxi(seg[node],lazy[node]);
        if(start!=end){
            lazy[2*node+1] = maxi(lazy[2*node+1], lazy[node]);
            lazy[2*node+2] = maxi(lazy[2*node+2], lazy[node]);

        }
        lazy[node]=0;


    }

    if(r<start||l>end||start>end){
        return ;
    }

    if(start>=l&&end<=r){

        seg[node] =max(seg[node],height);
        if(start!=end){

            lazy[2*node+1] = maxi(lazy[2*node+1], height);
            lazy[2*node+2] = maxi(lazy[2*node+2], height);
        }
        return ;
    }
    int mid=(start+end)/2;

    rangeUpdate(2*node+1,start,mid,l,r,height);
    rangeUpdate(2*node+2,mid+1,end,l,r,height);

    seg[node]=max(seg[2*node+1],seg[2*node+2]);

}

void finalize_heights(int node, int start, int end) {
    if(lazy[node] != 0) {
        seg[node] = maxi(seg[node], lazy[node]);
        if(start != end) {
            lazy[2*node+1] = maxi(lazy[2*node+1], lazy[node]);
            lazy[2*node+2] = maxi(lazy[2*node+2], lazy[node]);
        }
        lazy[node] = 0;
    }
    
    if(start == end) {
        final_heights[start] = seg[node];
        return;
    }
    
    int mid = (start + end) / 2;
    finalize_heights(2*node+1, start, mid);
    finalize_heights(2*node+2, mid+1, end);
}

void query(int uz) {
    finalize_heights(0, 0, uz-1);
    
    int prev_val = -1;
    for (int i = 0; i < uz; i++) {
        int current_height = final_heights[i];
        if (current_height != prev_val) {
            cout << uniq[i] << " " << current_height << endl;
            prev_val = current_height;
        }
    }
    cout<<endl;
}





int main(){

    for(int i = 0; i < 800005; i++){
        seg[i] = 0;
        lazy[i] = 0;
        final_heights[i] = 0;
    }

    int q;
    cin>>q;

    int query_types[q];
    int query_lefts[q];
    int query_rights[q];
    int query_heights[q];
    
    // Read and store all queries
    for(int i = 0; i < q; i++){
        cin >> query_types[i];
        
        if(query_types[i] == 0){
            cin >> query_lefts[i] >> query_rights[i] >> query_heights[i];
            
            arr[ep++] = query_lefts[i];
            arr[ep++] = query_rights[i];
        }
        else {
            query_lefts[i] = query_rights[i] = query_heights[i] = 0;
        }
    }

    mergeSort(arr,0,ep-1);

    int u_sz = 0;
    int  prev_u = -1;
    for (int i = 0; i < ep; i++) {
        if (arr[i] != prev_u) {
            uniq[u_sz++] = arr[i];
            prev_u = arr[i];
        }
    }

for (int i = 0; i < q; i++) {
        if (query_types[i] == 0) {
            int left_coord = query_lefts[i];
            int right_coord = query_rights[i];
            int height = query_heights[i];
            
            int left_idx = find_idx(left_coord, u_sz);
            int right_idx = find_idx(right_coord, u_sz);
            
            rangeUpdate(0, 0, u_sz-1, left_idx, right_idx - 1, height);
            
        } else {
            query(u_sz);
        }
    }
    return 0;
}