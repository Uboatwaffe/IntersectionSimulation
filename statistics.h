#ifndef SYMULACJASKRZYZOWANIA_STATISTICS_H
#define SYMULACJASKRZYZOWANIA_STATISTICS_H

#include <time.h>



/**
 * This function keeps track of average wait time for the cars that are on the top
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_top(const int task, const time_t time);


/**
 * This function keeps track of average wait time for the cars that are on the bottom
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_bottom(const int task, const time_t time);

/**
 * This function keeps track of average wait time for the cars that are on the left
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_left(const int task, const time_t time);


/**
 * This function keeps track of average wait time for the cars that are on the right
 * @param task ADD | RESET | GET ; ADD => adds another time ; RESET => resets the counting ; GET => returns current average wait time
 * @param time time of wait of a car
 * @return ADD => amount of cars counted ; RESET => 0 ; GET => average wait time | -1 if none cars passed
 */
float calculate_average_wait_right(const int task, const time_t time);

/**
 * This function keeps track how many cars passed through the top
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
int add_car_top(const int task, int amount);


/**
 * This function keeps track how many cars passed through the bottom
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
int add_car_bottom(const int task, int amount);


/**
 * This function keeps track how many cars passed through the left
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
int add_car_left(const int task, int amount);


/**
 * This function keeps track how many cars passed through the right
 * @param task ADD => adds specified amount ; RESET => resets the counter ; GET => returns the current counter
 * @param amount amount of cars that have passed
 * @return ADD | GET => amount of cars that have passed ; RESET => 0
 */
int add_car_right(const int task, int amount);


/**
 * This function keeps track of the longest queue for the top
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
int max_queue_top(int task, int amount);


/**
 * This function keeps track of the longest queue for the bottom
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
int max_queue_bottom(int task, int amount);


/**
 * This function keeps track of the longest queue for the left
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
int max_queue_left(int task, int amount);


/**
 * This function keeps track of the longest queue for the right
 * @param task ADD => possibly add a bigger queue ; RESET => reset the largest queue ; GET => return the biggest queue
 * @param amount new queue length
 * @return ADD | GET => largest queue ; RESET => 0
 */
int max_queue_right(int task, int amount);


/**
 * This function displays statistics after ending the simulation
 * @param manual flag that determines whether the program stopped itself or the user exited ( if user exited additional info displayed )
 * @param top probability of a car spawning on the top
 * @param down probability of a car spawning on the bottom
 * @param left probability of a car spawning on the left
 * @param right probability of a car spawning on the right
 */
void print_statistics(int manual, int top, int down, int left, int right);

#endif //SYMULACJASKRZYZOWANIA_STATISTICS_H
