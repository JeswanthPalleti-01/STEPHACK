// Test cases for PlayWise Core Components
#include <iostream>
#include <cassert>
#include "PlaywiseEngine.h" 

using namespace std;

void testPlaylistEngine() {
    Playlist playlist;

    // 1. Add songs
    playlist.addSong("Believer", "Imagine Dragons", 210);
    playlist.addSong("Levitating", "Dua Lipa", 190);
    playlist.addSong("Blinding Lights", "The Weeknd", 200);

    // 2. Delete song by index
    playlist.deleteSong(1); // Should remove "Levitating"

    // 3. Move song
    playlist.moveSong(1, 0); // Move "Blinding Lights" to front

    // 4. Reverse playlist
    playlist.reversePlaylist();

    // 5. Delete out-of-bound index (edge case)
    playlist.deleteSong(5); // Should handle gracefully

    // 6. Move to same index (no-op)
    playlist.moveSong(0, 0);

    // 7. Add after reverse
    playlist.addSong("Thunder", "Imagine Dragons", 230);

    // 8. Check order by traversing
    playlist.displayPlaylist();

    // 9. Delete last song
    playlist.deleteSong(2);

    // 10. Reverse empty playlist
    Playlist empty;
    empty.reversePlaylist();
}

void testPlaybackHistory() {
    PlaybackHistory history;
    Playlist playlist;
    playlist.addSong("Song A", "Artist X", 180);
    playlist.addSong("Song B", "Artist Y", 200);

    // 11. Play a song and undo
    Song* song = playlist.playNext();
    history.recordPlay(song);
    history.undoLastPlay(playlist);

    // 12. Undo when empty
    history.undoLastPlay(playlist);

    // 13. Multiple undo actions
    song = playlist.playNext();
    history.recordPlay(song);
    song = playlist.playNext();
    history.recordPlay(song);
    history.undoLastPlay(playlist);
    history.undoLastPlay(playlist);

    // 14. Undo with no playlist
    PlaybackHistory h2;
    h2.undoLastPlay(playlist); // Should be safe
}

void testSongRatingTree() {
    SongRatingTree tree;
    Song song1("Heat Waves", "Glass Animals", 210);
    Song song2("Peaches", "Justin Bieber", 200);
    Song song3("Bad Habits", "Ed Sheeran", 240);

    // 15. Insert songs
    tree.insertSong(song1, 5);
    tree.insertSong(song2, 4);
    tree.insertSong(song3, 4);

    // 16. Search by rating
    tree.searchByRating(4);

    // 17. Delete one song
    tree.deleteSong(song2.id);

    // 18. Search non-existing rating
    tree.searchByRating(1);

    // 19. Delete invalid ID
    tree.deleteSong("nonexistent_id");
}

void testSongLookupMap() {
    SongLookup lookup;
    Song song1("abc123", "Dynamite", "BTS", 180);
    Song song2("xyz789", "Stay", "The Kid LAROI", 200);

    // 20. Insert songs into map
    lookup.addToMap(song1);
    lookup.addToMap(song2);

    // 21. Lookup by ID
    assert(lookup.getByID("abc123")->title == "Dynamite");

    // 22. Lookup non-existent title
    assert(lookup.getByTitle("Ghost") == nullptr);
}

int main() {
    testPlaylistEngine();
    testPlaybackHistory();
    testSongRatingTree();
    testSongLookupMap();
    cout << "\nAll test cases ran successfully." << endl;
    return 0;
}
