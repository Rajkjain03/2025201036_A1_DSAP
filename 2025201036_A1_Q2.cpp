// Trie Harder
#include<iostream>
#include<vector>
#include <limits.h>
#include <numeric>
using namespace std;

//Implementign Trie Data structure 
class TrieN {
public:
    // pointer aryay for child nodes of each node
    TrieN* chld[26];
    // Used for indicating if ending of string if its a child node or not
    bool isLf;
    //to store the words
    string word;

    //Constructr 
    TrieN() {   
        // initialize the isLf variable with false which will keep tell if it is child node ore not
        // initialize every index of childNode aryay with NULL
        isLf = false;
        //traversing all children and iniitalize woth nullptr
        for (int i = 0; i < 26; i++) {
            chld[i] = nullptr;
        }
    }
};

    //method to insert int Trei
    void insertIntoTrie(TrieN *root, const string &ki){
        // Initialize the curr pointer with the root node
        TrieN *curr = root;
        // Iterate across the length of the string
        for(char c : ki){
            // Check if the node exists for the current character in the Trie
            if(curr -> chld[c - 'a'] == nullptr){
                // Keep the reference for the newly created node
                curr->chld[c-'a'] = new TrieN();
            }
            //move the curr node  to child node
            curr = curr->chld[c-'a'];
        }
        //set is leaf to true means end of string 
        curr->isLf = true;
        // store that ki in word string 
        curr->word = ki;
    }

    //Spell Check: Print ‘1’ if the string is present in the dictionary, otherwise ‘0’.
    //This function will check if that ki or word exist in the trie or not 
    bool spellCheckerFunction(TrieN *root,const string &ki ){
        //if root is null return false
        if(root == nullptr)return false;

        TrieN *curr = root;
        //travrsing the string 
        for (char c : ki)
        {
            // Check if the node exists for the current character in the Trie
            if (curr->chld[c - 'a'] == nullptr)
                return false;   

            // Move the curr pointer to thealready existing node for thecurrent character
            curr = curr->chld[c - 'a'];
        }

        //return the boolean value of theat node
        return curr->isLf ;
    }

    //traversing all the chld if it has any 
    void traverse(TrieN *curr,const string &ki, vector<string> &ary){
        //if its a leaf element just add that and return back.
        if(curr->isLf){
            //push into resulted aryay.
            ary.push_back(ki);
            return ;
        }
        //else traverse all child nodes and and the character of that node if it exist.
        for(int i=0; i< 26; i++){
            if(curr -> chld[i] != nullptr){
                char ch = 'a' + i;
                //recursively calling function
                traverse(curr->chld[i], ki + ch , ary);
            }
        }
    }

    //Autocomplete: Find all the words in the dictionary which begin with the given input.
    void autocompleteFunction(TrieN *root,const string &ki){
        TrieN *curr = root;
        //created array to store the result
        vector<string> ary;
        for (char c : ki)
        {
            // Check if the node exists for the current character in the Trie
            if (curr->chld[c - 'a'] == nullptr){
                cout << 0 << endl;
                return;
            }
            
            // Move the curr pointer to thealready existing node for thecurrent character
            curr = curr->chld[c - 'a'];
        }

        //after completely reading the ki we have to check if that node further has child or not.
        traverse(curr,ki,ary);
        //print size and all the autocompleted string.
        cout << ary.size() << endl;
        for(int i=0; i< ary.size(); i++){
            cout << ary[i] << endl;
        }

    }

    //Finding the word recursively in trie within a given Levenshtein distance.

    void findFunc(TrieN *curr, char ch,  const string &ki, vector<int> &row, vector<string> &ary){
        int n = ki.size();
        vector<int> col(n + 1);
        //Vector to store the new Levenshtein row for current prefix
        vector<int> currRow;

        //The first element of any Levenshtein row is the cost of insertions, which is simply the length of the prefix.
        currRow.push_back(row[0] + 1);

        //Traverse the characters to fill rest of the row
        for(int i=1; i<= ki.size(); i++){
            //If the character matches
            if(ki[i-1] == ch){
                currRow.push_back(row[i-1]);
            }
            //If the character don't matches
            else{
                currRow.push_back(min(row[i - 1] + 1, min(currRow[i - 1] + 1, row[i] + 1)));
            }
        }

        //checking if the (Levenshtein distance)of at most 3 and if its the leaf node store that result.
        if(currRow[n] <= 3 && curr->isLf){
            //(Levenshtein distance)of at most 3 and if its the leaf node store that result.
            ary.push_back(curr->word);
        }
        //min distacnce in the row
        int mini = INT_MAX;
        for (auto a : currRow)
            mini = min(mini, a);

        // continue the search recursively for all children if its dist is less then 3.
        if (mini <= 3)
        {   //traverse the child nodes
            for (int i = 0; i < 26; i++)
            {
                if (curr->chld[i] != nullptr){
                    char ch = 'a' + i;
                    //recursively call the funcktion
                    findFunc(curr->chld[i], ch, ki, currRow, ary);
                }  
            }   
        }
    }


    // Autocorrect: Find all the words in the dictionary which are at an edit distance (Levenshtein distance)
    // of at most 3 from the given input.
    // This function will find all the strings whose Levenshtein distances <= 3 i.e will help in autocorrection .
    void autocorrectFunction(TrieN *root,const string &ki){
        TrieN *curr = root;
        int n = ki.size();
        //Creating a vector to store current Levenshtein distances
        vector<int> row(n + 1);
        // ioat -> is used to Fills vector with 0, 1, 2...
        iota(row.begin(), row.end(), 0); 
        //Creating a vector to store the result of all the word whose (Levenshtein distance) <=3
        vector<string> ary;
        
        //traverse each child node and calculate the Levenshtein distances and if iths <= 3 store that in resulted array 
        for(int i=0; i<26; i++){
            if(curr->chld[i] != nullptr){
                char ch = 'a' + i;
                //row -> The previous row of Levenshtein distances
                //search recursively
                findFunc(curr->chld[i], ch , ki , row, ary);
            }
        }

        //print the resut
        cout << ary.size() << endl;
        for(int i=0; i< ary.size(); i++){
            cout << ary[i] << endl;
        }

    }       

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    //creating trie 
    TrieN *root = new TrieN();

    //taking input from usr
    int n,q;
    cin >> n >> q;

    //loop for inserting the string/words in to the trie
    for(int i=0; i<n; i++){
        string s ;
        cin >> s;
        //inserting into trie
        insertIntoTrie(root,s); 
    }

    //vector to store the integer which specifies which operation to perform and string t on which the operation has to perform
    vector<pair<int,string>> ans;
    for(int i=0; i<q; i++){
        int a;
        string t;
        cin >> a >> t;
        ans.push_back({a,t});
    }

    //traverse through the querries

    for(const auto &p : ans){
        if(p.first == 1){
            //ai = 1 means Spell Check operation needs to be done on ti .
            cout << spellCheckerFunction(root, p.second) << endl;
        }
        else if(p.first ==2){
            //ai = 2 means Autocomplete operation needs to be done on ti .
            autocompleteFunction(root, p.second);
        }else if(p.first ==3){
            //ai = 3 means Autocorrect operation needs to be done on ti .
            autocorrectFunction(root,p.second);
        }else{
            //If the input int is not 1, 2, 3.
            cout <<"Error in querry process pls check the input"<<endl;
            return 1;
        }
    }   
    
    return 0;
}

