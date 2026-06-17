#include <iostream>
#include <string>       // use for deal with "string" data type
#include <cstdlib>		// use for dynamic allocation
#include <sstream>		// use to read the song name in parse
#include <windows.h>	// use for GUI concept
using namespace std;
// Set the console window title
void setConsoleTitle(const string& title) {
    SetConsoleTitle(title.c_str());  
}
// Showing Message Box
void showMessage(const string &message) {
    MessageBox(NULL, message.c_str(), "Information", MB_OK | MB_ICONINFORMATION);
}
// Setting colorCode is a number between 0 and 15
void setConsoleTextColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);  
}
// Reset to default color of console
void resetConsoleColor() {
    setConsoleTextColor(7);  
}

// A "Structure" to store the 'Artist & Song' for media player
struct Song {
    string name;		// Song name 
    string artist;
// Default Constructor
    Song() : name(""), artist("") {}
// Parametrized Constructor
    Song(string n, string a) : name(n), artist(a) {}
// "Equality Operator" to check if same "song details" has entered
    bool operator==(const Song &other) const {
        return (this->name == other.name && this->artist == other.artist);
    }
// method to input "Song's Detail" from the user
    friend istream &operator>>(istream &in, Song &x) {
        cout << " Enter name of song: ";
        cin.ignore();
        string input;
        getline(in, input);
        stringstream ss(input);
        string word;
        x.name = "";
        int wordCount = 0;
        while (ss >> word && wordCount < 20) {
            if (wordCount > 0) {
                x.name += " ";
            }
            x.name += word;
            wordCount++;
        }
        cout << " Enter name of artist: ";
        getline(in, x.artist);
        return in;
    }
};
// "toLowerCase" method for case-insensitive comparison
void toLowerCase(string &str) {
    for (int i = 0; i < str.length(); i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + ('a' - 'A');
        }
    }
}
// "Node" class of linked-list to represent a single node i.e., song at a time
class Node {
public:
    Song data;
    Node* next;
// Parametrized Constructor of Node class
    Node(Song a) : data(a), next(NULL) {}
};
// "List" class of linked -list to implemet various operations
class LinkedList {
public:
    Node* head;

public:
// Default Constructor of linked-list
    LinkedList() : head(NULL) {}
// "Append" method to insert new song at the end of list
    void append(Song a) {
        Node* newNode = new Node(a);
        if (head == NULL) {
            head = newNode;
        } else {
            Node* currentptr = head;
            while (currentptr->next != NULL) {
                currentptr = currentptr->next;
            }
            currentptr->next = newNode;
        }
    }
// "Print" method to print the song's detail
    void print() {
        Node* currentptr = head;
        while (currentptr != NULL) {
            cout << "* " << currentptr->data.name << "  by  " << currentptr->data.artist << endl;
            currentptr = currentptr->next;
        }
        cout << "\n\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        cout << "\n\n" << endl;
    }
// "Bubble-Sort" method to sort all the songs(as per "song's name") alphabetically
    void sort() {
        if (head == NULL || head->next == NULL) {
            return;
        }
        Node* i;
        Node* j;
        Song temp;
        for (i = head; i != NULL; i = i->next) {
            for (j = i->next; j != NULL; j = j->next) {
                string nameI = i->data.name;
                string nameJ = j->data.name;
                toLowerCase(nameI);
                toLowerCase(nameJ);
                if (nameI > nameJ) {
                    temp = i->data;
                    i->data = j->data;
                    j->data = temp;
                }
            }
        }
    }
// "removSong" method to remove the song from the list
    void removeSong(Song song) {
        if (head == NULL) {
            cout << "\n Playlist is empty, cannot delete.\n" << endl;
            return;
        }
        Node* current = head;
        Node* prev = NULL;
        while (current != NULL) {
            if (current->data == song) {
                if (prev == NULL) {
                    head = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                cout << "\n Song removed successfully." << endl;
                return;
            }
            prev = current;
            current = current->next;
        }
        cout << "\n Song not found in the playlist." << endl;
    }
// "searchByArtist" method to search all the songs by the "Artist's name"
    void searchByArtist(const string &artist) {
        Node* current = head;
        bool found = false;
        while (current != NULL) {
            if (current->data.artist == artist) {
                cout << "\n* " << current->data.name << " by " << current->data.artist << endl;
                found = true;
            }
            current = current->next;
        }
        if (!found) {
            cout << "\n No songs found for the artist " << artist << endl;
        }
        cout << "\n\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        cout << "\n\n" << endl;
    }
// "isEmpty" method to check whether list is empty
    bool isEmpty() const {
        return head == NULL;
    }
// "Destructor" of list class
    ~LinkedList() {
        Node* current = head;
        while (current != NULL) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = NULL;
    }
};
// "Stack" class to maintain the stack of all the songs of linked-list
class Stack {
private:
    LinkedList& liked_songs;
public:
// Stack Constructor to initialize it with list
    Stack(LinkedList& list) : liked_songs(list) {}
// Pushing songs to stack
    void push(const Song& song) {
        liked_songs.append(song);
    }
// Poping songs from stack as per requirement
    void pop() {
        if (liked_songs.isEmpty()) {
            cout << " Stack is empty!" << endl;
        } else {
            liked_songs.removeSong(liked_songs.head->data);
        }
    }
// "Print" method to print all the songs from list to the stack
    void print() {
        liked_songs.print();
    }
// "removeSongfromstack" method to remove a specific song from stack
    void removeSongfromstack(const Song& targetSong) {
        liked_songs.removeSong(targetSong);
    }
// check  if stack is empty
    bool isEmpty() const {
        return liked_songs.isEmpty();
    }
};
// "Gana" class for song's storing in various events
class Gana {
public:
    LinkedList Playlist;
    LinkedList Liked_songs;
    LinkedList Inventory;

public:
// Add a song to both "Playlist & Inventory" list
    void add_to_playlist(const Song& x) {
        Playlist.append(x);
        Inventory.append(x);
        showMessage(" Song added to playlist!");  
        setConsoleTextColor(12);  
        cout << "\n Song added to playlist!\n" << endl;
        resetConsoleColor();  
        cout << "\n\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        cout << "\n\n" << endl;
    }
// Displays "all" the songs of the "Playlist"
    void view_playlist() {
        cout << "\n Your Playlist:\n" << endl;
        if (Playlist.isEmpty()) {
            cout << " Playlist is empty!" << endl;
        } else {
            Playlist.print();
        }
    }
// Add a song to "Liked Songs" list
    void like_a_song(const Song& a) {
        Liked_songs.append(a);
        showMessage(" Song added to Liked Songs List!");  
        setConsoleTextColor(12);  
        cout << "\n Song added to Liked Sons List!\n" << endl;
        resetConsoleColor();  
        cout << "\n\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        cout << "\n\n" << endl;
    }

// Display all "Liked Songs" list
    void view_likedsongs() {
        cout << " \nYour Liked Songs:\n" << endl;
        if (Liked_songs.isEmpty()) {
            cout << "\n Liked songs list is empty!\n" << endl;
        } else {
            Liked_songs.print();
        }
    }
// Sort the "Playlist" and "Inventory" alphabetically
    void sort_playlist() {
        Playlist.sort();
        Inventory.sort();
        cout << "\n Alphabetically Sorted Inventory of Songs:\n" << endl;
        Inventory.print();
    }
// Remove a song from the "Liked Songs" list
    void removefromlikedsongs(const Song& a) {
        Liked_songs.removeSong(a);
        showMessage(" Song removed from Liked Song's List!");  
        setConsoleTextColor(12);  
        cout << "\n Song removed from Liked Song's List'!\n" << endl;
        resetConsoleColor(); 
        cout << "\n\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        cout << "\n\n" << endl;
    }
// Remove a song from the "Playlist" list
    void removefromplaylist(const Song& a) {
        Playlist.removeSong(a); 
		showMessage(" Song removed from playlist!");  
        setConsoleTextColor(12);  
        cout << "\n Song removed from playlist!\n" << endl;
        resetConsoleColor();         
        cout << "\n\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        cout << "\n\n" << endl;
    }
// Adding song to "Inventory"
    void add_to_inventory(const Song& song) {
        Inventory.append(song);
    }
// Check if "Liked Song's" list is empty
    bool isLikedSongEmpty() {
        return Liked_songs.isEmpty();
    }
// Check if "Playlists" is empty
    bool isPlaylistEmpty() {
        return Playlist.isEmpty();
    }
// Display all the songs in "Inventory"
    void view_inventory() {
        cout << "\n Song Inventory:\n" << endl;
        if (Inventory.isEmpty()) {
            cout << "\n No songs in inventory!" << endl;
        } else {
            Inventory.print();
        }
    }
// Simulates playing a song by opening a "YouTube" search URL
    void play_song(const Song& song) {
        string songName = song.name;
        string url = " https://www.youtube.com/results?search_query=" + songName + "+" + song.artist;
        cout << "\n Playing your song: \"" << songName << "\" by " << song.artist << "!" << endl;
        system((" start " + url).c_str());
        cout << "\n\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        cout << "\n\n" << endl;
    }
};
// "Main" method for demonstrating the working of methods
int main() {
	setConsoleTitle("Media Player - Playlist Management"); 
    Song one("Dil diyan galan", "Atif Aslam");
    Song two("WAVY", "Karan Aujla");
    Song three("Kali kali zulfon", "Nusrat Fateh Ali Khan");
    Song four("Ju Tum Mere Ho", "Anuv Jain");
    Song five("Until I Found You", "Stephen Sanchez");

    Gana Bajao;
    int choice;

    Bajao.add_to_inventory(one);
    Bajao.add_to_inventory(two);
    Bajao.add_to_inventory(three);
    Bajao.add_to_inventory(four);
    Bajao.add_to_inventory(five);

    do {
// Display meny and prompt for the user's input
        cout << endl;
        cout << " ***********************************" << endl;
        cout << " *    SPOTIFY-LIKE                 *" << endl;
        cout << " *                MUSIC            *" << endl;
        cout << " *                     PLAYER      *" << endl;
        cout << " ***********************************\n\n" << endl;
        cout << "  1. Add to Playlist" << endl;
		cout << "  2. View Playlist" << endl;
        cout << "  3. Like a Song" << endl;
        cout << "  4. Sort Playlist Alphabetically" << endl;
        cout << "  5. View Liked Songs" << endl;
        cout << "  6. Remove from Playlist" << endl;
        cout << "  7. Remove from Liked Songs" << endl;
        cout << "  8. Search Song by Artist" << endl;
        cout << "  9. View Inventory" << endl;
        cout << " 10. Play a Song" << endl;
        cout << " 0. Exit" << endl;
        cout << "\n - - - - - - - - - - - - - - - - - -" << endl;
        cout << " Enter your choice: ";
        cin >> choice;
        system("cls");
// "Switch" to the related option
        switch (choice) {
        case 1: {
            cout << " *-------*-------*-------*-------*" << endl;
            cout << " *         ADD TO PLAYLIST       *" << endl;
            cout << " *-------*-------*-------*-------*" << endl;  
            Song selectedSong;
            cout << "\n Enter the details of the song:\n" << endl;
            cin >> selectedSong;
            Bajao.add_to_playlist(selectedSong);
            break;
        }
        case 2: {
            cout << " *-------*-------*-------*-------*" << endl;
            cout << " *          PLAYLIST             *" << endl;
            cout << " *-------*-------*-------*-------*" << endl;
            Bajao.view_playlist();
            break;
        }        
        case 3: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *          LIKE A SONG          *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            Song songToLike;
            cout << "\n Enter the song details to like:\n" << endl;
            cin >> songToLike;
            Bajao.like_a_song(songToLike);
            break;
        }
        case 4: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *          SORT PLAYLIST        *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            Bajao.sort_playlist();
            break;
        }
        case 5: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *          LIKED SONGS          *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            Bajao.view_likedsongs();
            break;
        }
        case 6: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *      REMOVE FROM PLAYLIST     *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            Song removeSongFromPlaylist;
            cout << "\n Enter the details of the song to remove from Playlist:\n" << endl;
            cin >> removeSongFromPlaylist;
            Bajao.removefromplaylist(removeSongFromPlaylist);
            break;
        }
        case 7: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *     REMOVE FROM LIKED SONGS   *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            Song removeSongFromLikedSongs;
            cout << "\n Enter the details of the song to remove from Liked Songs:\n" << endl;
            cin >> removeSongFromLikedSongs;
            Bajao.removefromlikedsongs(removeSongFromLikedSongs);
            break;
        }
        case 8: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *     SEARCH SONG BY ARTIST     *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            string artist;
            cout << "\n Enter the artist name to search for: ";
            cin.ignore();
            getline(cin, artist);
            Bajao.Playlist.searchByArtist(artist);
            break;
        }
        case 9: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *        VIEW INVENTORY         *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            Bajao.view_inventory();
            break;
        }
        case 10: {
            cout << " *-------*-------*-------*-------*" << endl; 
            cout << " *          PLAY A SONG          *" << endl;
            cout << " *-------*-------*-------*-------*" << endl; 
            Song songToPlay;
            cout << "\n Enter the song details to play:" << endl;
            cout << "(If details include more than 1 word then use 'dash { - }' for proper searching)\n" << endl;
            cin >> songToPlay;
            Bajao.play_song(songToPlay);
            break;
        }
        case 0:
            cout << " Exiting program." << endl;
            break;
        default:
            cout << "\n Invalid choice. Try again!" << endl;
            cout << "\n - - - - - - - - - - - - - - - - - -\n\n\n" << endl;
        }
    } while (choice != 0);

    return 0;
}
