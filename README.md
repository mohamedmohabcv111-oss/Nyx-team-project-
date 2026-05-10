Spotify Console Simulation (NYX)

Project Overview
Spotify Console Simulation (NYX) is a C++ console-based music player that simulates core backend features of a modern streaming platform
The system loads songs from a CSV dataset, supports prefix-based searching, manages a play queue, tracks listening history, and allows sorting by popularity
This project was developed for the Data Structures and Algorithms course and focuses on implementing optimized data structures and efficient algorithms.


# My Contributions:

# 1. Song Library — Doubly Linked List

Implementation
Designed the Song struct to act as a node in the linked list.
Each node stores:
Title
Artist
Duration
next pointer
prev pointer
Implemented dynamic insertion of songs loaded from a CSV file.
Managed bidirectional traversal for navigation and sorting support.


# 2. Play Queue — Queue (FIFO)

Implementation
Implemented the "Play Next" functionality using a queue.
Ensured constant-time enqueue and dequeue operations (O(1)).
Stored Song* pointers instead of duplicating song data to optimize memory usage.


# 3. Application Controller — Main Console Loop
I implemented the main run() function responsible for controlling the entire application flow.

Responsibilities
Designed the interactive console menu system.
Handled user input and validation.
Connected UI commands to the appropriate system components:
Search & Play
View Library
View History (Stack)
View Play Queue (Queue)
Play Next in Queue
Sort Library by Popularity
Delete from History
Managed program execution lifecycle until user exit.

# Architectural Role
The run() function acts as the central controller of the system, coordinating communication between:
Library (Doubly Linked List)
Search Engine (Trie)
History (Stack)
Play Queue (Queue)
