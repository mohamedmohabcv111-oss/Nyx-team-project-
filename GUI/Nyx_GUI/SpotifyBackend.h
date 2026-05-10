#ifndef SPOTIFY_BACKEND_H
#define SPOTIFY_BACKEND_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

// ==========================================
// PART 1: Data Structure (Doubly Linked List)
// ==========================================

struct Song {
    string title;
    string artist;
    string genre;
    int duration; // in milliseconds
    int playCount;

    Song* next;
    Song* prev;

    Song(string t, string a, string g, int d)
        : title(t), artist(a), genre(g), duration(d), playCount(0), next(nullptr), prev(nullptr) {
    }
};

// ==========================================
// PART 2: Search Engine (Trie)
// ==========================================

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    vector<Song*> songs; // Store pointers to songs ending here

    ~TrieNode() {
        for (auto& pair : children) delete pair.second;
    }
};

class SearchEngine {
private:
    TrieNode* root;

    string toLower(string s) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }

    // NEW HELPER: Recursively collects all songs starting from this node
    void collectAll(TrieNode* node, vector<Song*>& results) {
        if (!node) return;

        // 1. Add any songs found at this exact node
        for (Song* s : node->songs) {
            results.push_back(s);
        }

        // 2. Recursively check all children nodes (the "rest" of the words)
        for (auto& pair : node->children) {
            collectAll(pair.second, results);
        }
    }

public:
    SearchEngine() { root = new TrieNode(); }
    ~SearchEngine() { delete root; }

    void insert(Song* song) {
        if (!song) return;
        string title = toLower(song->title);
        TrieNode* current = root;
        for (char c : title) {
            if (current->children.find(c) == current->children.end()) {
                current->children[c] = new TrieNode();
            }
            current = current->children[c];
        }
        current->songs.push_back(song);
    }

    vector<Song*> search(string query) {
        query = toLower(query);
        TrieNode* current = root;

        // 1. Traverse down to the end of the user's input (Prefix)
        // e.g., if user types "Lo", we go L -> o
        for (char c : query) {
            if (current->children.find(c) == current->children.end()) {
                return {}; // No songs start with these letters
            }
            current = current->children[c];
        }

        // 2. Prefix found! Now collect everything below this point.
        // e.g., "Love", "Lovely", "Lost", "Lonely"
        vector<Song*> results;
        collectAll(current, results);

        return results;
    }
};

// ==========================================
// PART 3: Global Library Management
// ==========================================

class Library {
public:
    Song* head;
    Song* tail;
    SearchEngine searchEngine;

    Library() : head(nullptr), tail(nullptr) {}

    ~Library() {
        Song* current = head;
        while (current) {
            Song* temp = current;
            current = current->next;
            delete temp;
        }
    }

    // Helper to handle CSV quotes (e.g., "Pop, Rock")
    vector<string> parseCSVLine(const string& line) {
        vector<string> result;
        string cell;
        bool inQuotes = false;
        for (char c : line) {
            if (c == '\"') inQuotes = !inQuotes;
            else if (c == ',' && !inQuotes) {
                result.push_back(cell);
                cell.clear();
            }
            else {
                cell += c;
            }
        }
        result.push_back(cell);
        return result;
    }

    void loadFromCSV(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open " << filename << endl;
            return;
        }

        string line;
        getline(file, line); // Skip Header

        while (getline(file, line)) {
            vector<string> row = parseCSVLine(line);
            if (row.size() < 11) continue;

            string title = row[1];
            string artist = row[3];
            int duration = 0;
            try { duration = stoi(row[5]); }
            catch (...) {}
            string genre = row[10];

            addSongInternal(title, artist, genre, duration);
        }
    }

    void addSongInternal(string t, string a, string g, int d) {
        Song* newSong = new Song(t, a, g, d);
        if (!head) {
            head = tail = newSong;
        }
        else {
            tail->next = newSong;
            newSong->prev = tail;
            tail = newSong;
        }
        // Add to Trie immediately
        searchEngine.insert(newSong);
    }

    // --- Merge Sort (O(N log N)) ---
    Song* split(Song* source) {
        Song* fast = source;
        Song* slow = source;
        while (fast->next && fast->next->next) {
            fast = fast->next->next;
            slow = slow->next;
        }
        Song* temp = slow->next;
        slow->next = nullptr;
        return temp;
    }

    Song* merge(Song* first, Song* second) {
        if (!first) return second;
        if (!second) return first;

        // Sort by Play Count (Descending)
        if (first->playCount >= second->playCount) {
            first->next = merge(first->next, second);
            first->next->prev = first;
            first->prev = nullptr;
            return first;
        }
        else {
            second->next = merge(first, second->next);
            second->next->prev = second;
            second->prev = nullptr;
            return second;
        }
    }

    Song* mergeSort(Song* node) {
        if (!node || !node->next) return node;
        Song* second = split(node);
        node = mergeSort(node);
        second = mergeSort(second);
        return merge(node, second);
    }

    void sortByPopularity() {
        if (!head || !head->next) return;
        head = mergeSort(head);

        // Rebuild tail pointer
        Song* temp = head;
        while (temp->next) temp = temp->next;
        tail = temp;
    }
};

// ==========================================
// PART 4: History (Stack)
// ==========================================

struct HistoryNode {
    Song* songRef;
    HistoryNode* next;
    HistoryNode(Song* s) : songRef(s), next(nullptr) {}
};

class HistoryStack {
public:
    HistoryNode* top; // Public so ImGui can read it directly

    HistoryStack() : top(nullptr) {}

    void push(Song* song) {
        HistoryNode* newNode = new HistoryNode(song);
        newNode->next = top;
        top = newNode;
    }

    void remove(string songTitle) {
        if (!top) return;
        while (top && top->songRef->title == songTitle) {
            HistoryNode* temp = top;
            top = top->next;
            delete temp;
        }
        if (!top) return;
        HistoryNode* current = top;
        while (current->next) {
            if (current->next->songRef->title == songTitle) {
                HistoryNode* temp = current->next;
                current->next = current->next->next;
                delete temp;
            }
            else {
                current = current->next;
            }
        }
    }
};

// ==========================================
// PART 5: Play Queue (Queue)
// ==========================================

struct QueueNode {
    Song* songRef;
    QueueNode* next;
    QueueNode(Song* s) : songRef(s), next(nullptr) {}
};

class PlayQueue {
public:
    QueueNode* front; // Public so ImGui can read it directly
    QueueNode* rear;

    PlayQueue() : front(nullptr), rear(nullptr) {}

    void enqueue(Song* song) {
        QueueNode* newNode = new QueueNode(song);
        if (!rear) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    Song* dequeue() {
        if (!front) return nullptr;
        QueueNode* temp = front;
        Song* song = front->songRef;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return song;
    }

    bool isEmpty() { return front == nullptr; }
};

#endif
