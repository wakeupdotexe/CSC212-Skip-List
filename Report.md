1. **PROJECT OVERVIEW**

Team Members:  
 • \[Andrew-Amy Mott — andrew\_mott@uri.edu\]  
 • \[Courtney Wakim — [courtney\_wakim@uri.edu](mailto:courtney_wakim@uri.edu)\]  
 • \[Nourhan Hamdan — nhamdan@uri.edu\] 

TA or Instructor Consultation:  
Wilhelmina, spoke during lab on 10/21

GitHub Repository: \[[https\://github.com/wakeupdotexe/CSC212-Skip-List](https://github.com/wakeupdotexe/CSC212-Skip-List)\]  
 

2. **Problem \- what we built and for whom.** 

Some people have a passion for cultivating their own personal music library. However, managing such a library can become increasingly difficult as the number of songs collected grows. Users may have music files scattered across different folders, making it difficult to locate and play specific songs efficiently. Furthermore, trying to search through a standard list of mp3 files one by one can be tedious, particularly when your music collection is large in size.

To solve this problem, our group decided to develop an mp3 manager/player using C++. This program is designed for users who want a simple way to access, organize, search, and play songs from a personal music collection. Instead of relying on a conventional list, our project incorporates a splay-tree based data structure to elevate the experience of playing and maintaining your music library.

One of the main problems our project addresses is the inefficiency of repeatedly searching through unsorted collections. In a conventional linked list, finding a particular song requires a potential examination of every element, which would result in a worst-case search time of O(n). 	As the music library grows, this approach becomes even less efficient. Our implementation utilizes a splay tree to organize titles and improve access times for frequently played songs.

3. **Design \- the data structure, how it works, and its key operations.**

Our data structure is a splay tree. It follows the same properties as a Binary Search Tree. Additionally, any time an item is inserted or accessed, a procedure called “splaying” occurs. Splaying is a series of rotations that moves the inserted or accessed node to the root. That way, recent nodes are at the top, and accessing them again is faster.

When a splay tree splays, it performs a series of operations named zig, zig zig, and zig zag. For zig, if the accessed node is a child of the root, it rotates to the root. For zig zig, if the accessed node is the left child of a left child, or the right child of a right child, the grandparent is rotated with the parent, then the parent is rotated with the accessed node. For zig zag, if the accessed node is the left child of a right child, or the right child of a left child,  the accessed node is rotated with the parent, then the grandparent.

Our implementation includes several key operations:

* *Search*: locates songs using binary search tree comparisons and performs splaying.  
* *Insertion*: adds song nodes to the splay tree according to their names.   
* *Traversal*: visits and displays stored songs.  
* *Memory Management*: handles a recursive destruction operation that releases dynamically allocated nodes.

We also integrated external libraries to provide additional functionality:

- **TagLib**: extracts metadata from MP3 files.  
- **SFML Graphics**: provides the graphical window as well as the mouse-based interaction for browsing albums and selecting tracks.  
- **SFML Audio**: handles music playback.

4. **Analysis — time and space complexity of the main operations.**

All splay tree operations (search, insert, delete) have a time complexity of O(logn) amortized. As a draw-back, it also has a worst-case time complexity of O(n) for all its operations. The space complexity of a splay tree is O(n).

When performing a second action on the same node, it has a time complexity of O(1). The process of splaying has a time complexity equal to the given tree’s height, so O(logn) amortized and O(n) worst-case. Splaying occurs during most processes, but due to constants vanish, this is not reflected in their time complexities.

(sources:  
[https\://www\.geeksforgeeks.org/dsa/introduction-to-splay-tree-data-structure/](https://www.geeksforgeeks.org/dsa/introduction-to-splay-tree-data-structure/)  
[https\://www\.geeksforgeeks.org/dsa/searching-in-splay-tree/](https://www.geeksforgeeks.org/dsa/searching-in-splay-tree/))

5. **Evaluation — experiments against the baseline, with plots and a short discussion.**

	For evaluating our splay tree against the baseline (binary search tree), we conducted 5 tests and compared the amount of comparisons that are made to find a given song in the structure. The test descriptions are as follows:

1. each song in a random album is played a random amount of times (1-5) before moving on to the next track  
2. each song in a random album is played once and then has a 50% chance of being placed back in the queue  
3. creates a playlist of 15 random songs and creates a queue of 30 by randomly selecting songs from the playlist  
4. 30 random songs are played with possibility for duplicates  
5. 500 random songs are played with possibility for duplicates

	Since all of these tests incorporate elements of randomness, we ran each test with seeds 4, 7, and 63\. The repository contains a google sheet titled ‘MP3 PLAYER TESTS’ that has all of the calculations for these tests, and the graphs within the ‘TEST GRAPHS’ folder have been made from that data. These graphs will be referenced in the following discussion.  
In these graphs, ‘CHANGE’ is the ratio of average work done to retrieve a song from a splay tree and average work done to retrieve a song from a binary search tree. Change for a given song is shown on the Y axis for all graphs while the amount of plays for a given song is shown on the X axis for graphs 1, 2, 3, and 5\. The data produced for test 4 seed 7 resulted in a queue with no repeats, so plays are not displayed. A change ratio below 1 would signify improvement, as that would mean the use of a splay list decreased the amount of work needed to find a given song, on average.  Each point on the graphs represents an individual song. Individual songs lie on the X axis of the test 4 graph in play order.   
	Test 1 was the most basic and easily met our expectations. All songs that were repeated after their initial play had a change ratio \<1, as those songs were already at the root when being searched for another time. Songs that were only played once, however, had a change ratio \>1. The results for test 2 were mixed, with only a few songs having change ratios \<1 in seed 4\. The results for seeds 7 and 63 were much more in line with our test 1 findings, where only songs that did not get replayed had change ratios \>1. All results for test 3 fell in line with this standard as well.  
For test 4, both seeds 7 and 63 had no instances of repeated songs. Since the splay tree structure works best for retrieving an item multiple times, this was a really interesting case to see how it might fall short. Very few songs in seed 7 had a change ratio \<1, and a vast majority of them are \>1. It also seems like the more songs that are played (and the more the tree is splayed), the more work it takes to get from node to node. Test 5 had a much larger queue, so there were many more opportunities for repeat plays than in test 4\. While there is a lot of variation in the change ratios, it still seems like the more times a song is played, the less work it takes for it to be retrieved from a splay tree.  
Even though splay trees were not always practical, there are some use cases in which they can be very helpful. A splay tree structure would work best for listeners who play specific songs, albums, or playlists on repeat, as it reduces a lot of the work it would take to find the same song again in close succession. For some songs replayed during tests 1 and 2, the splay tree structure reduced the needed work to find a song to 1/3rd of the work it would take within a binary search tree. 

6. **AI usage — where AI tools were used, what they got wrong, and what you had to fix or reject.**

	We utilized Copilot within VSCode to create and debug the final graphical interface for the MP3 player. There were a couple things it got wrong, like trying to open a non-existent file for the font or not formatting conditionals with {} braces. Luckily, these were not hard fixes. We rejected a few pieces of code that would have limited the amount of songs visible on the screen so that the program could work as intended. We also used Copilot to help compile and debug the program once we integrated our libraries.  

7. **Contributions — who did what.**

Andrew-Amy implemented playing  
 the songs using SFML and accessing song metadata using TagLib.

Courtney Wakim wrote the main splay tree structures, methods, and baseline tests, as well as used Copilot to form the final graphical interface.

Nourhan Hamdan developed the initial menu system and user-input handling.