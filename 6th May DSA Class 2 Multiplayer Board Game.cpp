#include<iostream>
#include<string>
using namespace std;

struct Node {
    int id;
    int score;
    Node* next;

    Node(int i, int s) {
        id = i;
        score = s;
        next = NULL;
    }
};

class Game {
    Node* head;
    Node* current;

public:
    Game() {
        head = NULL;
        current = NULL;
    }

    void addPlayer(int id, int score) {
        Node* newNode = new Node(id, score);
        if (head == NULL) {
            head = newNode;
            newNode->next = head;
            current = head;
        }
        else {
            Node* temp = head;
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = newNode;
            newNode->next = head;
        }
        cout << "Player " << id << " added." << endl;
    }

    void removePlayer(int id) {
        if (head == NULL) {
            cout << "No players." << endl;
            return;
        }

        Node* temp = head;
        Node* prev = NULL;

        do {
            if (temp->id == id) {
                if (temp == current) {
                    current = current->next;
                }

                if (prev == NULL) {
                    Node* tail = head;
                    while (tail->next != head) {
                        tail = tail->next;
                    }
                    head = head->next;
                    tail->next = head;
                }
                else {
                    prev->next = temp->next;
                }

                delete temp;
                cout << "Player " << id << " removed." << endl;
                return;
            }
            prev = temp;
            temp = temp->next;
        } while (temp != head);

        cout << "Player not found." << endl;
    }

    void nextTurn() {
        if (current == NULL) return;
        current = current->next;
        cout << "Now it's Player " << current->id << "'s turn. Score: " << current->score << endl;
    }

    void skipPlayer() {
        if (current == NULL) return;
        cout << "Player " << current->id << " is skipped." << endl;
        current = current->next->next;
        cout << "Now it's Player " << current->id << "'s turn." << endl;
    }

    void checkWinner() {
        if (head == NULL) {
            cout << "No players left." << endl;
            return;
        }
        if (head->next == head) {
            cout << "Game Over! Winner is Player " << head->id << " with score " << head->score << endl;
        }
        else {
            cout << "Game still running." << endl;
        }
    }

    void display() {
        if (head == NULL) {
            cout << "No players." << endl;
            return;
        }
        Node* temp = head;
        cout << "ID  | Score" << endl;
        cout << "----------" << endl;
        do {
            cout << temp->id << "   | " << temp->score << endl;
            temp = temp->next;
        } while (temp != head);
    }
};

int main() {
    Game g;

    g.addPlayer(1, 0);
    g.addPlayer(2, 0);
    g.addPlayer(3, 0);
    g.addPlayer(4, 0);

    cout << "\n--- Players ---" << endl;
    g.display();

    cout << "\n--- Turns ---" << endl;
    g.nextTurn();
    g.nextTurn();

    cout << "\n--- Skip Player ---" << endl;
    g.skipPlayer();

    cout << "\n--- Remove Player 2 ---" << endl;
    g.removePlayer(2);
    g.display();

    cout << "\n--- Remove Player 3 ---" << endl;
    g.removePlayer(3);

    cout << "\n--- Remove Player 4 ---" << endl;
    g.removePlayer(4);

    cout << "\n--- Check Winner ---" << endl;
    g.checkWinner();

    return 0;
}