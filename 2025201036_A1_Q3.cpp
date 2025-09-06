#include <iostream>

using namespace std;

//  basically sizes of arrays
const int maxQry = 100005;
const int maxCrd = 200010;

// This class is used to store the queries aand thier respictive inputs
class Store {
private:
    //qType-> this will store the type of the querru
    //qType = 0 -> Type 1 (Update): 0 left coordinate right coordinate new height Update the height of
    //the banner for the given stall.
    //qType = 1 -> Type 2 (Silhouette): 1 Print the current silhouette.
    int qType;
    //left cordinate, right cordinate, height of banner 
    long long left, right, height;

public:
    //constructor to initialize the data members
    Store() {
        qType = -1;
        left = 0;
        right = 0;
        height = 0;
    }

    //set querry type 
    void setqType(int t) {
        qType = t;
    }

    //setData to store the data
    void setData(long long l, long long r, long long h) {
        this->left = l;
        this->right = r;
        this->height = h;
    }

    //return the querry type
    int getqType() const {
        return qType;
    }

    //return the left cordinate
    long long getLeftCord() const {
        return left;
    }

    //return the right cordinate
    long long getRightCord() const {
        return right;
    }

    //return the right cordinate
    long long getHieght() const {
        return height;
    }
};

// Createing a Segment Tree data structure for the efficient range maximum queries and updates.with lazy prapogation
class SgmtTree {
public:
    //creating arrays
    //t-> will store the segment tree.
    long long t[4 * maxCrd];
    //lz -> will store the pending updates.
    long long lz[4 * maxCrd];
    //store the number of leaves.
    int size;

    //Initializing the class members


    void sgmtTreeInit(int n) {
        size = 1;
        while (size < n) size *= 2;
        for (int i = 0; i < 2 * size; i++) {
            t[i] = 0;
            lz[i] = 0;
        }
    }

    int  getSizeOfTree(){
        return size;
    }

    //this function for lazy update -> if there is any pending update this function will update this 
    void pushFunc(int idx, int segL, int segR) {
        //checking if there is pending update
        if (lz[idx] != 0) {
            //if there is pending update first handle the update part by updating our existing main tree 
            t[idx] = max(t[idx], lz[idx]);
            // Only pushFunc to children if they exist
            if (segR - segL > 1) { 
                //if its not the leaf element
                //updatingleft child of main tree
                t[2 * idx] = max(t[2 * idx], lz[idx]);
                 //updating right childmain tree
                t[2 * idx + 1] = max(t[2 * idx + 1], lz[idx]);
                 //updating left child lazy tree
                lz[2 * idx] = max(lz[2 * idx], lz[idx]);
                 //updating right child lazy tree
                lz[2 * idx + 1] = max(lz[2 * idx + 1], lz[idx]);
            }
            //Clear lazy tag of the current node
            //signifies that lazy update has been done 
            lz[idx] = 0;
        }
    }

    //This function will add element in our main tree and keep updating them 
    void updateFunc(int l, int r, long long h, int idx, int segL, int segR) {
        //check for any pending update
        pushFunc(idx, segL, segR);

        //If there is No overlap just return
        if (r <= segL || l >= segR) {
            return;
        }

        //If there is complete overlap
        if (l <= segL && segR <= r) {
            lz[idx] = max(lz[idx], h);
            pushFunc(idx, segL, segR);
            return;
        }
        //If there is a partial overlap -> then we have to traverse in both direction i.e both children has to be traversed
        int m = (segL + segR) / 2;
        //go to the left side of the tree
        updateFunc(l, r, h, 2 * idx, segL, m);
        //go to the right side of the tree
        updateFunc(l, r, h, 2 * idx + 1, m, segR);
        //update the tree with maximum value of left and right sub tree node.
        t[idx] = max(t[2 * idx], t[2 * idx + 1]);
    }


    //This function will return the hieghts
    long long   queryFunc(int pos, int idx, int segL, int segR) {
        //check if there any pending update
        pushFunc(idx, segL, segR);

        //leaf node just return the hieght
        if (segR - segL == 1) {
            return t[idx];
        }

        //calculate the mid index
        int m = (segL + segR) / 2;
        
        if (pos < m) {
            //traverse to left part of the tree i.e left child
            return queryFunc(pos, 2 * idx, segL, m);
        } else {
            //traverse to right part of the tree i.e left child
            return queryFunc(pos, 2 * idx + 1, m, segR);
        }
    }

};

// Finding index using binary search on sorted array 
int bSrch(long long ary[], int n, long long target) {
    //two variable index will be first and last elemtn
    int left = 0, right = n - 1;
    //travers till both variable not cross each other
    while (left <= right) {
        //calculate mid index
        int m = left + (right - left) / 2;
        //if its middle element just return 
        if (ary[m] == target) {
            return m;
        } 
        //if it is less then target this means element will lie in right side of array 
        else if (ary[m] < target) {
            left = m + 1;
        } 
        //if it is less then target this means element will lie in left side of array 
        else {
            right = m - 1;
        }
    }
    //if element not exist
    return -1; 
}

//this function will merge two sorted part of the array 
void hlpMrgFunc(long long  ary[], long long  left, long long  m, long long  right) {
    // calulate array part sizes of the two temporary subarrays
    long long  n1 = m - left + 1;
    long long  n2 = right - m;

    // temporary arrays to keep the 2 sorted part
    long long* temp1 = new long long [n1];
    long long* temp2 = new long long [n2];

    // From original array Copy data to first temporary array
    for (int i = 0; i < n1; i++) {
        temp1[i] = ary[left + i];
    }
    // From original array Copy data to second temporary array
    for (int j = 0; j < n2; j++) {
        temp2[j] = ary[m + 1 + j];
    }

    // Merge the temporary arrays back into ary[left..right]
    // starting index of first subarray
    int i = 0;
    // starting index of second subarray
    int j = 0; 
    // starting index of merged subarray
    int k = left; 


    //copy the values back to the origian array 
    while (i < n1 && j < n2) {
        if (temp1[i] <= temp2[j]) {
            ary[k] = temp1[i];
            i++;
        } else {
            ary[k] = temp2[j];
            j++;
        }
        k++;
    }

    // if there are remaining elements Copy that also
    //this loop will run if one loop is bigger then other one.
    while (i < n1) {
        ary[k] = temp1[i];
        i++;
        k++;
    }

    while (j < n2) {
        ary[k] = temp2[j];
        j++;
        k++;
    }
    
    // cleant the memory
    delete[] temp1;
    delete[] temp2;
}


//Sorting Function
//I have used merger sort becouse of (O(nlogn)) time complexity.
void mrgSrt(long long  ary[], long long  left, long long  right) {
    //if 0 or 1 element already sorted
    if (left >= right) {
        return;
    }
    
    //calculate the mid
    //Divide the array in two part 
    long long  m = left + (right - left) / 2;

    //Use recursion to sort left and right part 
    mrgSrt(ary, left, m);
    mrgSrt(ary, m + 1, right);

    // Merge the sorted halves ussing hlpMrgFunc fucntion
    hlpMrgFunc(ary, left, m, right);
}

//array to store the querries
Store q[maxQry];
//array to store the cordinates
long long Buf[maxCrd];
SgmtTree s;
//array to store the heigths
long long hgt[maxCrd];



 // Remove Duplicate from array 
int remDup(int cnt){
    int uc = 0;
    if (cnt > 0) {  
        Buf[uc++] = Buf[0];
        for (int i = 1; i < cnt; i++) {
            if (Buf[i] != Buf[i - 1]) {
                Buf[uc++] = Buf[i];
            }
        }
    }
    return uc;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int qt;
    cin >> qt;
    
    //Store the original queryFunc count before it's modified.
    int qryCnt = qt;

    //keep the current array count.
    int cnt = 0;
    
    // Read all queries and collect coordinates
    for (int i = 0; i < qryCnt; i++) {
        int t;
        cin >> t;
        q[i].setqType(t);

        if (q[i].getqType() == 0) {
            long long l, r, h;
            cin >> l >> r >> h;
            q[i].setData(l, r, h);
            Buf[cnt++] = l;
            Buf[cnt++] = r;
        }
    }

    //To handle edge cases for starting with ground and ending with ground we have to add 0 and largest value
    //store 0 so that it make shure that the silhouette always starts at coordinate 0 with a height of 0.
    Buf[cnt++] = 0;
    //adding largest value at last , The height at this distant point will be 0, showint that silhote has reached the ground
    Buf[cnt++] = 1e9;

    // Sorting the array
    mrgSrt(Buf, 0, cnt-1);

    int uc = 0;
    // Remove Duplicate from array 
    uc = remDup(cnt);

    //update the curent count
    cnt = uc;
    
    // Initialize segment tree with new current coordinate count
    s.sgmtTreeInit(cnt);
    
    int size = s.getSizeOfTree();
    // use the stored qryCnt for the processing loop.
    for (int i = 0; i < qryCnt; i++) {
        if (q[i].getqType() == 0) {
            // Find compressed indices using binary search 
            int leftInd = bSrch(Buf, cnt, q[i].getLeftCord());
            int rightInd = bSrch(Buf, cnt, q[i].getRightCord());
            
            if (leftInd != -1 && rightInd != -1 && leftInd < rightInd) {
                s.updateFunc(leftInd, rightInd, q[i].getHieght(), 1 , 0 , size);
            }
        } else if(q[i].getqType() == 1){
            // store all points to build silhouette
            for (int j = 0; j < cnt; j++) {
                hgt[j] = s.queryFunc(j, 1, 0, size);
            }
            
            // Generate and print silhouette
            long long prevHeight = -1;
            
            for (int j = 0; j < cnt; j++) {
                if (hgt[j] != prevHeight) {
                    cout << Buf[j] << " " << hgt[j] << "\n";
                    prevHeight = hgt[j];
                }
            }
        }else{
            cout << "Enter correct Querry Type.";
        }
    }
    
    return 0;
}