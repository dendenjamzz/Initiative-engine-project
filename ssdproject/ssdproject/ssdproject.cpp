#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// 1. SINGLY LINKED LIST: Unit Inventory
struct Item {
    string name;
    Item* next;
};

// 2. DOUBLY LINKED LIST: Action History (Undo/Redo capability)
struct Action {
    string description;
    Action* prev;
    Action* next;
};

// 3. HEAP (Priority Queue) Logic for Turn Order
struct Unit {
    string name;
    int delay; // Lower delay means higher priority
};

void minHeapify(vector<Unit>& heap, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap.size() && heap[left].delay < heap[smallest].delay) smallest = left;
    if (right < heap.size() && heap[right].delay < heap[smallest].delay) smallest = right;

    if (smallest != i) {
        swap(heap[i], heap[smallest]);
        minHeapify(heap, smallest);
    }
}

// Main Game Logic
int main() {
    // --- HEAP SECTION ---
    vector<Unit> turnOrder = { {"Knight", 15}, {"Archer", 5}, {"Mage", 10}, {"Orc", 2} };

    // Build Heap (Transforming vector into a Min-Heap)
    for (int i = turnOrder.size() / 2 - 1; i >= 0; i--) {
        minHeapify(turnOrder, i);
    }

    cout << "--- BATTLE INITIATIVE (Min-Heap) ---" << endl;
    while (!turnOrder.empty()) {
        Unit current = turnOrder[0];
        cout << "Turn: " << current.name << " (Delay: " << current.delay << ")" << endl;

        // Remove root from heap
        turnOrder[0] = turnOrder.back();
        turnOrder.pop_back();
        minHeapify(turnOrder, 0);
    }

    // --- DOUBLY LINKED LIST SECTION ---
    Action* move1 = new Action{ "Attacked Orc", nullptr, nullptr };
    Action* move2 = new Action{ "Healed Knight", move1, nullptr };
    move1->next = move2;

    cout << "\n--- ACTION HISTORY (Doubly Linked List) ---" << endl;
    Action* curr = move2;
    cout << "Current Action: " << curr->description << endl;
    if (curr->prev) cout << "Undo possible: " << curr->prev->description << endl;

    // --- SINGLY LINKED LIST SECTION ---
    Item* inv = new Item{ "Health Potion", new Item{"Mana Crystal", nullptr} };
    cout << "\n--- INVENTORY (Singly Linked List) ---" << endl;
    while (inv) {
        cout << "Item: " << inv->name << endl;
        inv = inv->next;
    }

    return 0;
}