Assignment 1 -
Name - Raj k jain   
Roll Number - 2025201036

### Q1 - To Execute ->
g++ 2025201036_A1_Q1.cpp  $(pkg-config --cflags --libs opencv4)
./a.out sample_input/sample2.jpeg

Approach -> Seam carving using dynamic programming. (opencv)
1. Taking image path from command-line argument
2. Storing the image in matrix using openCv
3. Taking Image size as input.
4. running loop till our final image size matches the inpute size.
5. calculating energy for each Vertical seam and removing that seam until we get the final output.
6. calculating energy for each Horizontal seam and removing that seam until we get the final output.
7. Displaying the final output image.

    
### Q2 - To Execute ->
g++ 2025201036_A1_Q2.cpp  
./a.out

Approch -> Implemented Trie Data structure to handle operations like Spell Check, Autocomplete, Autocorrect.
1. Inserting the input words into trie.
2. Spell Check -> traverse from root node and traverse the child for every character and if we reach leaf node and our search word also end just return true else false.
3. Autocomplete -> Check if the node exists for the current character in the Trie , Move the curr pointer to thealready existing node for thecurrent character, traversing all the chld if it has any.
4. Autocorrect -> Finding all words in the dictionary that are "close" to the key. "Closeness" is measured by Levenshtein distance(<=3).
    initial row The first Levenshtein row (row) is created.it represents the cost of transforming an empty string into word row = [0, 1, 2, 3, . .. ].
    calling findFunc function for each child of the root it will traverse the child till the Levenshtein <= 3 and if its a leaf node then it will add that resulted array.

    Sample Input:-> 

        10 4
        consider
        filters
        filers
        entitled
        tilers
        litter
        dames
        filling
        grasses
        fitter
        1 litter
        1 dame
        2 con
        3 filter

    Sample Output:-> 

        1
        0
        1
        consider
        5
        filers
        filters
        fitter
        litter
        tilers


### Q3 - To Execute -> 
g++ 2025201036_A1_Q3.cpp  
./a.out

Approach -> Implemented using segment tree with lazy propogation for (logn) querry updation.
    segment tree is used to perform range querry and in this case also we have to perform range operation.

    input ->   
                8
                0 0 5 10
                0 2 7 15
                0 6 9 18
                1
                0 2 7 20
                1
                0 5 15 25
                1

    Output ->   0 10
                2 15
                6 18
                9 0
                0 10
                2 20
                7 18
                9 0
                0 10
                2 20
                5 25
                15 0
