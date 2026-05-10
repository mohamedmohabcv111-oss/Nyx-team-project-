#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <limits>

using namespace std;

//===================================
//Khaled Ashraf               234002
//Shahd Hassan                234036
//Shahd Mohamed               234020
//Mariam Mohamed              234039
//Ahmed Mohamed               234306
//Mohamed Mohab               234043
//===================================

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

    // Constructor
    Song(string t, string a, string g, int d)
        : title(t), artist(a), genre(g), duration(d), playCount(0), next(nullptr), prev(nullptr) {}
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

    // Recursively collects all songs starting from this node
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
// PART 3: Global Library Management (Merge Sort & CSV)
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
            } else {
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

        int count = 0;
        while (getline(file, line)) {
            vector<string> row = parseCSVLine(line);
            if (row.size() < 11) continue;

            // Mapping based on your specific CSV structure
            string title = row[1];
            string artist = row[3];
            int duration = 0;
            try { duration = stoi(row[5]); } catch (...) {}
            string genre = row[10];

            addSongInternal(title, artist, genre, duration);
            count++;
        }
        cout << "Loaded " << count << " songs from library.\n";
    }

    void addSongInternal(string t, string a, string g, int d) {
        Song* newSong = new Song(t, a, g, d);
        if (!head) {
            head = tail = newSong;
        } else {
            tail->next = newSong;
            newSong->prev = tail;
            tail = newSong;
        }
        // Add to Trie immediately
        searchEngine.insert(newSong);
    }

    void display() {
        Song* temp = head;
        if (!temp) cout << "Library is empty.\n";
        while (temp) {
            cout << "[" << temp->title << "] by " << temp->artist
                 << " (" << temp->playCount << " plays)\n";
            temp = temp->next;
        }
    }

    // --- Optimization: Merge Sort (O(N log N)) ---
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
        } else {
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

        cout << "Library sorted by popularity (Merge Sort).\n";
    }
};

// ==========================================
// PART 4: History (Stack)
// ==========================================

struct HistoryNode {
    Song* songRef; // Pointer to actual song, not a copy
    HistoryNode* next;
    HistoryNode(Song* s) : songRef(s), next(nullptr) {}
};

class HistoryStack {
private:
    HistoryNode* top;

public:
    HistoryStack() : top(nullptr) {}

    void push(Song* song) {
        HistoryNode* newNode = new HistoryNode(song);
        newNode->next = top;
        top = newNode;
    }

    void view() {
        if (!top) {
            cout << "History is empty.\n";
            return;
        }
        cout << "--- Recently Played ---\n";
        HistoryNode* current = top;
        while (current) {
            cout << current->songRef->title << " - " << current->songRef->artist << endl;
            current = current->next;
        }
    }

    // Remove specific song from history stack
    void remove(string songTitle) {
        if (!top) return;

        // Handle head removal
        while (top && top->songRef->title == songTitle) {
            HistoryNode* temp = top;
            top = top->next;
            delete temp;
        }

        if (!top) return;

        // Handle middle removal
        HistoryNode* current = top;
        while (current->next) {
            if (current->next->songRef->title == songTitle) {
                HistoryNode* temp = current->next;
                current->next = current->next->next;
                delete temp;
            } else {
                current = current->next;
            }
        }
        cout << "Removed '" << songTitle << "' from history.\n";
    }

    void clear() {
        while (top) {
            HistoryNode* temp = top;
            top = top->next;
            delete temp;
        }
        cout << "History cleared.\n";
    }
};

// ==========================================
// PART 5: Play Queue (Queue - FIFO)
// ==========================================

struct QueueNode {
    Song* songRef;
    QueueNode* next;
    QueueNode(Song* s) : songRef(s), next(nullptr) {}
};

class PlayQueue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    PlayQueue() : front(nullptr), rear(nullptr) {}

    void enqueue(Song* song) {
        QueueNode* newNode = new QueueNode(song);
        if (!rear) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
        cout << "Added to Queue: " << song->title << endl;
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

    void view() {
        if (!front) { cout << "Queue is empty.\n"; return; }
        cout << "--- Up Next ---\n";
        QueueNode* temp = front;
        while (temp) {
            cout << temp->songRef->title << endl;
            temp = temp->next;
        }
    }
};

// ==========================================
//  Main Application
// ==========================================

class SpotifyApp {
private:
    Library library;
    HistoryStack history;
    PlayQueue queue;
    Song* currentSong;

    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    SpotifyApp() : currentSong(nullptr) {}

    void loadLibrary(string filename) {
        library.loadFromCSV(filename);
    }

    void playSong(Song* s) {
        if (!s) return;
        currentSong = s;
        currentSong->playCount++;
        history.push(currentSong);
        cout << "\n🎶 NOW PLAYING: " << currentSong->title << " by " << currentSong->artist << " 🎶\n";
    }

    void playNextInQueue() {
        if (queue.isEmpty()) {
            cout << "Queue is empty. Pick a song to play.\n";
        } else {
            playSong(queue.dequeue());
        }
    }

    void searchAndAction() {
        cout << "Enter song title to search: ";
        string query;
        getline(cin, query); // Use getline for spaces

        vector<Song*> results = library.searchEngine.search(query);

        if (results.empty()) {
            cout << "No songs found.\n";
        } else {
            cout << "Found " << results.size() << " song(s):\n";
            for (int i = 0; i < results.size(); i++) {
                cout << i + 1 << ". " << results[i]->title << " by " << results[i]->artist << endl;
            }

            cout << "Enter ID to play (or 0 to cancel): ";
            int choice;
            cin >> choice;
            clearInput();

            if (choice > 0 && choice <= results.size()) {
                cout << "1. Play Now\n2. Add to Queue\nChoice: ";
                int action;
                cin >> action;
                clearInput();
                if (action == 1) playSong(results[choice - 1]);
                else if (action == 2) queue.enqueue(results[choice - 1]);
            }
        }
    }

    void run() {
        int choice;
        while (true) {
            cout << "\n=== NYX CONSOLE ===\n";
            cout << "1. Search & Play\n";
            cout << "2. View Library\n";
            cout << "3. View History\n";
            cout << "4. View Play Queue\n";
            cout << "5. Play Next in Queue\n";
            cout << "6. Sort Library by Popularity\n";
            cout << "7. Delete from History\n";
            cout << "8. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            clearInput();

            switch (choice) {
            case 1: searchAndAction(); break;
            case 2: library.display(); break;
            case 3: history.view(); break;
            case 4: queue.view(); break;
            case 5: playNextInQueue(); break;
            case 6: library.sortByPopularity(); break;
            case 7: {
                cout << "Enter exact song title to remove from history: ";
                string t; getline(cin, t);
                history.remove(t);
                break;
            }
            case 8: cout << "Goodbye!\n"; return;
            default: cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    SpotifyApp app;
    app.loadLibrary("playlist.csv");
    app.run();
    return 0;
}
