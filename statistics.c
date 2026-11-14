#include <stdio.h>
#include <time.h>

/**
 * Code for ADD action
 */
#define ADD 0

/**
 * Code for RESET action
 */
#define RESET 1

/**
 * Code for GET action
 */
#define GET 2



/**
 * This function keeps track of average wait time for the cars that are on the top
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_top(const int task, const time_t time) {
    static time_t average = 0;
    static float counter = 0;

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


/**
 * This function keeps track of average wait time for the cars that are on the bottom
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_bottom(const int task, const time_t time) {
    static time_t average = 0;
    static float counter = 0;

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


/**
 * This function keeps track of average wait time for the cars that are on the left
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_left(const int task, const time_t time) {
    static time_t average = 0;
    static float counter = 0;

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


/**
 * This function keeps track of average wait time for the cars that are on the right
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_right(const int task, const time_t time) {
    static time_t average = 0;
    static float counter = 0;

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

/**
 * This function keeps track how many cars passed through the top
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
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


/**
 * This function keeps track how many cars passed through the bottom
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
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


/**
 * This function keeps track how many cars passed through the left
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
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


/**
 * This function keeps track how many cars passed through the right
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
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


/**
 * This function keeps track of the longest queue for the top
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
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


/**
 * This function keeps track of the longest queue for the bottom
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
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


/**
 * This function keeps track of the longest queue for the left
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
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


/**
 * This function keeps track of the longest queue for the right
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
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

/**
 * This function displays statistics after ending the simulation
 * @param manual flag that determines whether the program stopped itself or the user exited ( if user exited additional info displayed )
 * @param top probability of a car spawning on the top
 * @param down probability of a car spawning on the bottom
 * @param left probability of a car spawning on the left
 * @param right probability of a car spawning on the right
 */
void print_statistics(int manual, int top, int down, int left, int right) {
    printf("\nSTATISTICS:\n");
    printf("\nUP:\n");
    printf("\tAmount of cars that came from UP: %d\n", add_car_top(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_top(GET, 0));
    printf("\tAverage wait: %.2fs\n", calculate_average_wait_top(GET, 0));
    printf("\tProbability: %d%%\n", top);
    printf("\nDOWN:\n");
    printf("\tAmount of cars that came from DOWN: %d\n", add_car_bottom(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_bottom(GET, 0));
    printf("\tAverage wait: %.2fs\n", calculate_average_wait_bottom(GET, 0));
    printf("\tProbability: %d%%\n", down);
    printf("\nLEFT:\n");
    printf("\tAmount of cars that came from LEFT: %d\n", add_car_left(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_left(GET, 0));
    printf("\tAverage wait: %.2fs\n", calculate_average_wait_left(GET, 0));
    printf("\tProbability: %d%%\n", left);
    printf("\nRIGHT:\n");
    printf("\tAmount of cars that came from RIGHT: %d\n", add_car_right(GET, 0));
    printf("\tBiggest queue: %d\n", max_queue_right(GET, 0));
    printf("\tAverage wait: %.2fs\n", calculate_average_wait_right(GET, 0));
    printf("\tProbability: %d%%\n", right);

    printf("\n");

    if (manual) {
        printf("Since you stopped the program yourself there may have been directions\nthat had no traffic come through them, they are represented by -1s average wait time\nMoreover the average wait time is only counted for the cars that left the intersection\n(the ones left in the simulation were omitted)\n\n\n");
    }

}