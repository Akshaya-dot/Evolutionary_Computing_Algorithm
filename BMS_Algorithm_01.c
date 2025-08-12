#include <stdio.h>

// Function that tells whether a given room contains the treasure
int treasure_found(int room_number) {
    int treasure_room = 73; // Hidden treasure location
    return room_number == treasure_room;
}

int main() {
    int start_room = 1;
    int end_room = 100;
    int steps = 0;

    printf("=== British Museum Search (Number Maze) ===\n");
    printf("Exploring rooms from %d to %d...\n\n", start_room, end_room);

    // Walk through each room in order
    for (int current_room = start_room; current_room <= end_room; current_room++) {
        steps++;
        printf("Entering room #%d\n", current_room);

        if (treasure_found(current_room)) {
            printf("\n Treasure found in room #%d!\n", current_room);
            printf("Total rooms visited: %d\n", steps);
            return 0;
        }
    }

    printf("\nTreasure not found in the given range.\n");
    return 0;
}
