#include <stdio.h>
#include <time.h>


#define ADD 0
#define RESET 1
#define GET 2


int calculate_average_wait_top(const int task, const time_t time) {
    static time_t average = 0;
    static int counter = 0;

    if (task == RESET) {
        average = 0;
        return average;
    } else if (task == GET) {
        if (counter == 0) {
            return -1;
        }

        return average / counter;
    } else {
        average += time;
        counter++;
        return counter;
    }
}


int calculate_average_wait_bottom(const int task, const time_t time) {
    static time_t average = 0;
    static int counter = 0;

    if (task == RESET) {
        average = 0;
        return average;
    } else if (task == GET) {
        if (counter == 0) {
            return -1;
        }

        return average / counter;
    } else {
        average += time;
        counter++;
        return counter;
    }
}


int calculate_average_wait_left(const int task, const time_t time) {
    static time_t average = 0;
    static int counter = 0;

    if (task == RESET) {
        average = 0;
        return average;
    } else if (task == GET) {
        if (counter == 0) {
            return -1;
        }

        return average / counter;
    } else {
        average += time;
        counter++;
        return counter;
    }
}


int calculate_average_wait_right(const int task, const time_t time) {
    static time_t average = 0;
    static int counter = 0;

    if (task == RESET) {
        average = 0;
        return average;
    } else if (task == GET) {
        if (counter == 0) {
            return -1;
        }

        return average / counter;
    } else {
        average += time;
        counter++;
        return counter;
    }
}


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

void print_statistics(int manual, int top, int down, int left, int right) {
    printf("\nSTATISTICS:\n");
    printf("\nUP:\n");
    printf("\tAmount of cars that came from UP: %d\n", add_car_top(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_top(GET, 0));
    printf("\tAverage wait: %ds\n", calculate_average_wait_top(GET, 0));
    printf("\tProbability: %d%%\n", top);
    printf("\nDOWN:\n");
    printf("\tAmount of cars that came from DOWN: %d\n", add_car_bottom(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_bottom(GET, 0));
    printf("\tAverage wait: %ds\n", calculate_average_wait_bottom(GET, 0));
    printf("\tProbability: %d%%\n", down);
    printf("\nLEFT:\n");
    printf("\tAmount of cars that came from LEFT: %d\n", add_car_left(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_left(GET, 0));
    printf("\tAverage wait: %ds\n", calculate_average_wait_left(GET, 0));
    printf("\tProbability: %d%%\n", left);
    printf("\nRIGHT:\n");
    printf("\tAmount of cars that came from RIGHT: %d\n", add_car_right(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_right(GET, 0));
    printf("\tAverage wait: %ds\n", calculate_average_wait_right(GET, 0));
    printf("\tProbability: %d%%\n", right);

    printf("\n");

    if (manual) {
        printf("Since you stopped the program yourself there may have been directions\nthat had no traffic come through them, they are represented by -1s average wait time\nMoreover the average wait time is only counted for the cars that left the intersection\n(the ones left in the simulation were omitted)\n\n\n");
    }

}