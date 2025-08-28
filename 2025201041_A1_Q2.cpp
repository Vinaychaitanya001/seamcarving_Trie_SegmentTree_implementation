#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int alsize=26;

struct Trie
{
    /* data */
    Trie *child[alsize];
    bool flag;

    Trie(){
        flag=false;
        for(int i=0;i<alsize;i++){
            child[i]=NULL;
        }
    }
};
bool contains( vector<string>& vec,  string& str) {
    for(int i=0; i<vec.size(); i++) {
        if(vec[i] == str) {
            return true;
        }
    }
    return false;
}

void insert(Trie *root,string word){

    Trie *temp=root;

    for(int i=0;i<word.size();i++){
        int index=word[i]-'a';
        if(temp->child[index]==NULL){
            temp->child[index]=new Trie();
        }
        temp=temp->child[index];

    }
    temp->flag=true;
}

bool search(Trie *root,string word){
    Trie *temp=root;
    for(int i=0;i<word.size();i++){

        if(temp->child[word[i]-'a']==NULL){
            return false;
        }
        temp=temp->child[word[i]-'a'];

    }
    if(temp->flag==false){
        return false;
    }

    return true;
}

void findWords(Trie* node, string currentPrefix) {

    if(node->flag==true){
        cout<<currentPrefix<<endl;
    }

    for(int i=0;i<26;i++){
        if(node->child[i]!=NULL){
            currentPrefix += ('a'+i);
            findWords(node->child[i],currentPrefix);
            currentPrefix.pop_back();
        }
    }
}

void autoComplete(Trie* root,string word){

    Trie *temp=root;
    for(int i=0;i<word.size();i++){

        if(temp->child[word[i]-'a']==NULL){
            cout<<"0"<<endl;
            cout<<"this prefix doen't exit please check again: "<<endl;
            return ;
        }
        temp=temp->child[word[i]-'a'];

    }  
    cout<<"1"<<endl;
    findWords(temp,word);
}

void autoCorrect(Trie *root,string word,string t,vector<string>&ans,int index,int dist){

    if(dist<0){
        return ;
    }
    if(root->flag==true){
        
        if(dist>=word.size()-index){
            if(!contains(ans,t)){
                //  cout<<t<<endl;
                ans.push_back(t);
            }
            // ans.push_back(t);
        }
    }
     
    for(int i=0;i<26;i++){
        if(root->child[i]!=NULL){
            if(('a'+i)==word[index]){
                t += word[index];

                autoCorrect(root->child[i],word,t,ans,index+1,dist);
                t.pop_back();
            }
            else{ 
                //insert
                t += ('a'+i);
                autoCorrect(root->child[i],word,t,ans,index,dist-1);
                t.pop_back();
                //delete
                autoCorrect(root,word,t,ans,index+1,dist-1);
                //replace
                t+='a'+i;
                autoCorrect(root->child[i],word,t,ans,index+1,dist-1);
                t.pop_back();  
            }
        }

    }

}



int main(){

    int n;
    int q;

    cin>>n;
    cin>>q;
    Trie *root=new Trie();
    for(int i=0;i<n;i++){
        string word;
        cin>>word;
        insert(root,word);
    }

    int query_types[q];
    string query_strings[q];

    for(int i=0;i<q;i++){
        int type;
        string word;

        cin>>type;
        cin>>word;
        query_types[i]=type;
        query_strings[i]=word;
        
    }

    for(int i=0;i<q;i++){
        

        if(query_types[i]==1){
            // cout<<endl;
            // cout<<"\n";
            if(search(root,query_strings[i])){
                cout<<"1"<<endl;
            }
            else{
                cout<<"0"<<endl;
            }
        }

        if(query_types[i]==2){
            // cout<<endl;
            // findWords(root,word);
            // cout<<"\n";
            autoComplete(root,query_strings[i]);
        }

        if(query_types[i]==3){
            // cout<<endl;
            // cout<<"\n";
            string t="";
            vector<string>ans;
            autoCorrect(root,query_strings[i],t,ans,0,3);
            cout<<ans.size()<<endl;
            for(int i=0;i<ans.size();i++){
                cout<<ans[i]<<endl;
            }
        }
    

    }




    return 0;
}