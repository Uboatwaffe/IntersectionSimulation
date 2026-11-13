#include <stdio.h>

#define ADD 0
#define RESET 1
#define GET 2

int add_car_top(const int task, int amount) {
    static int counter = 0;

    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        counter += amount;
        return counter;
    }
}

int add_car_bottom(const int task, int amount) {
    static int counter = 0;

    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        counter += amount;
        return counter;
    }
}

int add_car_left(const int task, int amount) {
    static int counter = 0;

    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        counter += amount;
        return counter;
    }
}

int add_car_right(const int task, int amount) {
    static int counter = 0;

    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        counter += amount;
        return counter;
    }
}

int max_queue_top(int task, int amount) {
    static int counter = 0;
    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        if (amount > counter) {
            counter = amount;
        }
        return counter;
    }
}

int max_queue_bottom(int task, int amount) {
    static int counter = 0;
    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        if (amount > counter) {
            counter = amount;
        }
        return counter;
    }
}

int max_queue_left(int task, int amount) {
    static int counter = 0;
    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        if (amount > counter) {
            counter = amount;
        }
        return counter;
    }
}

int max_queue_right(int task, int amount) {
    static int counter = 0;
    if (task == RESET) {
        counter = 0;
        return counter;
    } else if (task == GET) {
        return counter;
    } else {
        if (amount > counter) {
            counter = amount;
        }
        return counter;
    }
}

void print_statistics() {
    printf("\nSTATISTICS\n");
    printf("\nUP:\n");
    printf("\tAmount of cars that came from UP: %d\n", add_car_top(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_top(GET, 0));
    printf("\nDOWN:\n");
    printf("\tAmount of cars that came from DOWN: %d\n", add_car_bottom(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_bottom(GET, 0));
    printf("\nLEFT:\n");
    printf("\tAmount of cars that came from LEFT: %d\n", add_car_left(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_left(GET, 0));
    printf("\nRIGHT:\n");
    printf("\tAmount of cars that came from RIGHT: %d\n", add_car_right(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_right(GET, 0));
    printf("\n");
}