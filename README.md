DSAPS Assignment 1
Name: Aringi Vinay Chaitanya
Roll Number: 2025201041

Question 1: Seam Carving
Approach: Implements content-aware image resizing by iteratively finding and removing the lowest-energy seam. A 2D array stores pixel energies calculated with a dual-gradient function, and dynamic programming identifies the optimal seam. OpenCV is used for image I/O.

To Compile:

g++ -o 2025201041_A1_Q1 2025201041_A1_Q1.cpp `pkg-config --cflags --libs opencv4`

To Run:

./2025201041_A1_Q1 <input_path> <output_path> <new_width> <new_height>

Question 2: Trie Harder
Approach: Uses a Trie data structure to store a dictionary for spell checking, autocompletion, and autocorrection. Autocomplete uses DFS from the prefix node, and autocorrect finds words within a Levenshtein distance of 3.

To Compile:

g++ -o 2025201041_A1_Q2 2025201041_A1_Q2.cpp

To Run:

./2025201041_A1_Q2 < input.txt

Question 3: Battle of the Banners
Approach: A Segment Tree with lazy propagation is used to efficiently manage banner heights and query the overall silhouette. This allows for O(log N) updates and queries. Coordinate compression is used to handle large coordinate values.

To Compile:

g++ -o 2025201041_A1_Q3 2025201041_A1_Q3.cpp

To Run:

./2025201041_A1_Q3 < input.txt

