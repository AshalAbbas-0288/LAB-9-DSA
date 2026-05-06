#include<iostream>
#include<string>
using namespace std;

struct Node {
    int id;
    string name;
    float duration;
    Node* next;
    Node* prev;

    Node(int i, string n, float d) {
        id = i;
        name = n;
        duration = d;
        next = NULL;
        prev = NULL;
    }
};

class Playlist {
    Node* head;
    Node* tail;
    Node* current;

public:
    Playlist() {
        head = NULL;
        tail = NULL;
        current = NULL;
    }

    void addSong(int id, string name, float duration) {
        Node* newNode = new Node(id, name, duration);
        if (head == NULL) {
            head = tail = newNode;
            current = head;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void deleteSong(string name) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->name == name) {
                if (temp == current) {
                    if (current->next != NULL)
                        current = current->next;
                    else
                        current = current->prev;
                }
                if (temp->prev != NULL)
                    temp->prev->next = temp->next;
                else
                    head = temp->next;

                if (temp->next != NULL)
                    temp->next->prev = temp->prev;
                else
                    tail = temp->prev;

                delete temp;
                cout << "Song deleted." << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Song not found." << endl;
    }

    void playNext() {
        if (current != NULL && current->next != NULL) {
            current = current->next;
            cout << "Now Playing: " << current->id << " - " << current->name << " (" << current->duration << " min)" << endl;
        }
        else {
            cout << "No next song." << endl;
        }
    }

    void playPrev() {
        if (current != NULL && current->prev != NULL) {
            current = current->prev;
            cout << "Now Playing: " << current->id << " - " << current->name << " (" << current->duration << " min)" << endl;
        }
        else {
            cout << "No previous song." << endl;
        }
    }

    void shuffle() {
        if (head == NULL || head == tail) return;

        Node* temp = head;
        while (temp != NULL) {
            Node* nextNode = temp->next;
            Node* hold = temp->next;
            temp->next = temp->prev;
            temp->prev = hold;
            temp = nextNode;
        }

        Node* hold = head;
        head = tail;
        tail = hold;
        current = head;
        cout << "Playlist reversed." << endl;
    }

    void display() {
        Node* temp = head;
        if (temp == NULL) {
            cout << "Playlist is empty." << endl;
            return;
        }
        cout << "ID  | Name            | Duration" << endl;
        cout << "---------------------------------" << endl;
        while (temp != NULL) {
            cout << temp->id << "   | " << temp->name << "  | " << temp->duration << " min" << endl;
            temp = temp->next;
        }
    }
};

int main() {
    Playlist p;

    p.addSong(1, "Believer", 3.5);
    p.addSong(2, "Faded", 4.2);
    p.addSong(3, "Rockstar", 3.8);
    p.addSong(4, "Blinding Lights", 4.0);

    cout << "--- Playlist ---" << endl;
    p.display();

    cout << "\n--- Play Next ---" << endl;
    p.playNext();
    p.playNext();

    cout << "\n--- Play Previous ---" << endl;
    p.playPrev();

    cout << "\n--- Delete Faded ---" << endl;
    p.deleteSong("Faded");
    p.display();

    cout << "\n--- Shuffle ---" << endl;
    p.shuffle();
    p.display();

    return 0;
}