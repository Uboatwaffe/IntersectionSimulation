// BOOLEAN VARIABLES
/**
 * Boolean true
 */
#define TRUE 1

/**
 * Boolean false
 */
#define FALSE 0


// DIRECTION DEFINITIONS
/**
 * Code for signalling that the car is coming from the left
 */
#define DIRECTION_LEFT (-1)
/**
 * Code for signalling that the car is coming from the right
 */
#define DIRECTION_RIGHT (-2)
/**
 * Code for signalling that the car is coming from the top
 */
#define DIRECTION_UP (-3)
/**
 * Code for signalling that the car is coming from the bottom
 */
#define DIRECTION_DOWN (-4)


// SIZE DEFINITIONS
/**
 * Amount of cars that will be shown in each lane in each direction at a single time
 */
#define CARS_SHOWN 8
/**
 * Amount of chars it takes to represent a car
 */
#define CARS_STRING_SIZE 7

/**
 * Amount of chars it takes to represent the whole intersection
 */
#define INTERSECTION_SIZE ((CARS_STRING_SIZE * 2) + 2)


// INTERSECTION ASCII ELEMENTS
/**
 * Char that represents the begging and ending of a direction, it also separates the oncoming traffic
 */
#define VERTICAL_CURB 'I'
/**
 * Char that represents spacing between the vertical lanes
 */
#define VERTICAL_LINE ':'
/**
 * Char that represents the begging and ending of a direction, it also separates the oncoming traffic
 */
#define HORIZONTAL_CURB '~'
/**
 * Char that represents spacing between the horizontal lanes
 */
#define HORIZONTAL_SEPARATOR '-'


// Codes for actions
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


// Environmental variables
/**
 * Amount of lanes that the program shall paint
 */
#define LANES 4

/**
 * Amount of open lanes on the left
 */
#define LEFT_LANES (LANES - 0)

/**
 * Amount of open lanes on the right
 */
#define RIGHT_LANES (LANES - 0)

/**
 * Amount of open lanes on the top
 */
#define TOP_LANES (LANES - 0)

/**
 * Amount of open lanes on the bottom
 */
#define BOTTOM_LANES (LANES - 0)

/**
 * The amount of delay in s between every new paint
 */
#define INTERVAL 2

/**
 * Amount of cars that are permitted to cross the intersection during a direction change
 */
#define CARS_PER_INTERVAL 5

/**
 * Amount of cars that are generated on the beginning of the simulation
 */
#define MAX_CARS_ON_START 10

/**
 * Maximal amount of cars that are permitted to exist in the simulation at a single time
 */
#define MAX_CARS 1000

/**
 * Amount of cars generated every second interval
 */
#define MAX_GENERATED_CARS 3

/**
 * Relative path to the saving location
 */
#define FILE_PATH "files/file.txt"