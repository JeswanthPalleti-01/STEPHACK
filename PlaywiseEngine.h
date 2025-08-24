#ifndef PLAYWISE_ENGINE_H
#define PLAYWISE_ENGINE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <stack>

using namespace std;

struct Song {
    string id;
    string title;
    string artist;
    int duration;

    Song() : id(""), title(""), artist(""), duration(0) {}

    Song(string t, string a, int d);
    Song(string _id, string t, string a, int d);
};


struct SongNode {
    Song data;
    SongNode* prev;
    SongNode* next;
    SongNode(Song s) : data(s), prev(nullptr), next(nullptr) {}
};

class Playlist {
private:
    SongNode* head;
    SongNode* tail;

public:
    Playlist();
    void addSong(string title, string artist, int duration);
    void deleteSong(int index);
    void moveSong(int from_index, int to_index);
    void reversePlaylist();
    Song* playNext(); // Removes and returns the first song
    void displayPlaylist();
};

class PlaybackHistory {
private:
    stack<Song> history;

public:
    void recordPlay(Song* song);
    void undoLastPlay(Playlist& playlist);
};

class SongLookup {
private:
    unordered_map<string, Song> byID;
    unordered_map<string, Song> byTitle;

public:
    void addToMap(const Song& song);
    Song* getByID(const string& id);
    Song* getByTitle(const string& title);
    bool removeByID(const string& id);
};

struct BSTNode {
    int rating;
    vector<Song> songs;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int r) : rating(r), left(nullptr), right(nullptr) {}
};

class SongRatingTree {
private:
    BSTNode* root;
    BSTNode* insert(BSTNode* root, int rating);
    BSTNode* findNode(BSTNode* root, int rating);
    bool deleteSongHelper(BSTNode* root, const string& id);

public:
    SongRatingTree();
    void insertSong(const Song& song, int rating);
    vector<Song> searchByRating(int rating);
    bool deleteSong(const string& id);
};

#endif
