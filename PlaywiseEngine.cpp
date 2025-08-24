#include "PlaywiseEngine.h"
#include <iostream>
#include <algorithm>
using namespace std;

// Song Struct
Song::Song(string t, string a, int d)
    : title(t), artist(a), duration(d) {
    id = title + "_" + artist;
}

Song::Song(string _id, string t, string a, int d)
    : id(_id), title(t), artist(a), duration(d) {}

/*************** Playlist Engine ***************/
Playlist::Playlist() : head(nullptr), tail(nullptr) {}

void Playlist::addSong(string title, string artist, int duration) {
    Song newSong(title, artist, duration);
    SongNode* node = new SongNode(newSong);
    if (!head) {
        head = tail = node;
    } else {
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
}

void Playlist::deleteSong(int index) {
    SongNode* curr = head;
    for (int i = 0; curr && i < index; i++) curr = curr->next;
    if (!curr) return;

    if (curr->prev) curr->prev->next = curr->next;
    else head = curr->next;

    if (curr->next) curr->next->prev = curr->prev;
    else tail = curr->prev;

    delete curr;
}

void Playlist::moveSong(int from_index, int to_index) {
    if (from_index == to_index) return;

    SongNode* curr = head;
    for (int i = 0; curr && i < from_index; i++) curr = curr->next;
    if (!curr) return;

    Song song = curr->data;
    deleteSong(from_index);

    SongNode* node = new SongNode(song);
    if (to_index == 0) {
        node->next = head;
        if (head) head->prev = node;
        head = node;
        if (!tail) tail = node;
        return;
    }

    SongNode* pos = head;
    for (int i = 0; pos && i < to_index - 1; i++) pos = pos->next;
    if (!pos) return;

    node->next = pos->next;
    node->prev = pos;
    if (pos->next) pos->next->prev = node;
    pos->next = node;
    if (!node->next) tail = node;
}

void Playlist::reversePlaylist() {
    SongNode *curr = head, *temp = nullptr;
    while (curr) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev;
    }
    if (temp) head = temp->prev;
}

Song* Playlist::playNext() {
    if (!head) return nullptr;
    SongNode* temp = head;
    Song* result = new Song(temp->data);
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete temp;
    return result;
}

void Playlist::displayPlaylist() {
    SongNode* curr = head;
    cout << "Playlist:\n";
    while (curr) {
        cout << "  " << curr->data.title << " by " << curr->data.artist << endl;
        curr = curr->next;
    }
}

/*************** Playback History ***************/
void PlaybackHistory::recordPlay(Song* song) {
    if (song) history.push(*song);
}

void PlaybackHistory::undoLastPlay(Playlist& playlist) {
    if (history.empty()) {
        cout << "Nothing to undo.\n";
        return;
    }
    Song last = history.top();
    history.pop();
    playlist.addSong(last.title, last.artist, last.duration);
}

/*************** Song Rating Tree (BST) ***************/
SongRatingTree::SongRatingTree() : root(nullptr) {}

BSTNode* SongRatingTree::insert(BSTNode* root, int rating) {
    if (!root) return new BSTNode(rating);
    if (rating < root->rating) root->left = insert(root->left, rating);
    else if (rating > root->rating) root->right = insert(root->right, rating);
    return root;
}

void SongRatingTree::insertSong(const Song& song, int rating) {
    if (!root) root = new BSTNode(rating);
    else root = insert(root, rating);

    BSTNode* node = findNode(root, rating);
    node->songs.push_back(song);
}

BSTNode* SongRatingTree::findNode(BSTNode* root, int rating) {
    if (!root) return nullptr;
    if (root->rating == rating) return root;
    if (rating < root->rating) return findNode(root->left, rating);
    return findNode(root->right, rating);
}

vector<Song> SongRatingTree::searchByRating(int rating) {
    BSTNode* node = findNode(root, rating);
    return node ? node->songs : vector<Song>{};
}

bool SongRatingTree::deleteSongHelper(BSTNode* root, const string& id) {
    if (!root) return false;
    bool found = false;
    auto& songs = root->songs;
    songs.erase(remove_if(songs.begin(), songs.end(), [&](Song s) {
        if (s.id == id) {
            found = true;
            return true;
        }
        return false;
    }), songs.end());
    return found || deleteSongHelper(root->left, id) || deleteSongHelper(root->right, id);
}

bool SongRatingTree::deleteSong(const string& id) {
    return deleteSongHelper(root, id);
}

/*************** Song Lookup (HashMap) ***************/
void SongLookup::addToMap(const Song& song) {
    byID[song.id] = song;
    byTitle[song.title] = song;
}

Song* SongLookup::getByID(const string& id) {
    auto it = byID.find(id);
    return it != byID.end() ? &it->second : nullptr;
}

Song* SongLookup::getByTitle(const string& title) {
    auto it = byTitle.find(title);
    return it != byTitle.end() ? &it->second : nullptr;
}

bool SongLookup::removeByID(const string& id) {
    auto it = byID.find(id);
    if (it == byID.end()) return false;
    byTitle.erase(it->second.title);
    byID.erase(it);
    return true;
}
