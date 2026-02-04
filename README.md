This program simulates a battle system. It uses a Min-Heap to determine the turn order (the unit with the lowest "delay" value goes first). 
It uses a Doubly Linked List to allow the player to "Undo" or "Reorder" planned tactical actions.

What it does:

Turn Management: Automatically sorts units using a Heap.

Action History: Tracks player moves in a Doubly Linked List so you can traverse backward and forward.

Dynamic Inventory: Adds/removes items using a Singly Linked List.
