#pragma once

#include "raylib.h"
#include "ADTList.h"

// Χαρακτηριστικά αντικειμένων
#define UPDATE_STATE_FRAMES 4
#define SNAKE_SIZE 20
#define EAGLE_SIZE 20
#define EAGLE_SPEED 5
#define APPLE_SIZE 30
#define EAGLE_TURN_PROB 0.07
#define MIN_APPLES_NUM 8
#define MIN_EAGLES_NUM 8
#define MIN_DIST (0.7 * SCREEN_WIDTH)    
#define MAX_DIST (1.5 * SCREEN_WIDTH)

#define SCREEN_WIDTH 800	// Πλάτος της οθόνης
#define SCREEN_HEIGHT 800	// Υψος της οθόνης

typedef enum {
	UP, DOWN, LEFT, RIGHT
} Direction;

typedef enum {
	APPLE, EAGLE
} ObjectType;

// Πληροφορίες για κάθε αντικείμενο
typedef struct object {
	ObjectType type;			// Τύπος (Μήλο, Αετός)
	Vector2 position;			// Θέση
	double size;				// Μέγεθος (pixels)
	Direction direction;		// Προς τα πού κινείται
}* Object;

// Γενικές πληροφορίες για την κατάσταση του παιχνιδιού
typedef struct state_info {
	List snake;					// οι θέσεις του σώματος του φιδιού
	Direction snake_direction;	// Προς τα πού κινείται το φίδι
	bool playing;				// true αν το παιχνίδι είναι ενεργό (false μετά από game over)
	bool paused;				// true αν το παιχνίδι είναι paused
	int score;					// το τρέχον σκορ
}* StateInfo;

// Πληροφορίες για το ποια πλήκτρα είναι πατημένα
typedef struct key_state {
	bool up;	// true αν το αντίστοιχο πλήκτρο είναι πατημένο
	bool down;
	bool left;
	bool right;
	bool enter;
	bool n;
	bool p;
}* KeyState;

// Η κατάσταση του παιχνιδιού (handle)
typedef struct state* State;


// Δημιουργεί και επιστρέφει την αρχική κατάσταση του παιχνιδιού

State state_create();

// Επιστρέφει τις βασικές πληροφορίες του παιχνιδιού στην κατάσταση state

StateInfo state_info(State state);

// Επιστρέφει μια λίστα με όλα τα αντικείμενα του παιχνιδιού στην κατάσταση state,
// των οποίων η θέση position βρίσκεται εντός του παραλληλογράμμου με πάνω αριστερή
// γωνία top_left και κάτω δεξιά bottom_right.

List state_objects(State state, Vector2 top_left, Vector2 bottom_right);

// Ενημερώνει την κατάσταση state του παιχνιδιού μετά την πάροδο 1 frame.
// Το keys περιέχει τα πλήκτρα τα οποία ήταν πατημένα κατά το frame αυτό.

void state_update(State state, KeyState keys);

// Καταστρέφει την κατάσταση state ελευθερώνοντας τη δεσμευμένη μνήμη.

void state_destroy(State state);
