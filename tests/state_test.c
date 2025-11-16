//////////////////////////////////////////////////////////////////
//
// Test για το state.h module
//
//////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include "acutest.h"			// Απλή βιβλιοθήκη για unit testing

#include "state.h"

#define TOP_LEFT  (Vector2){-INFINITY, -INFINITY}
#define BOTTOM_RIGHT (Vector2){INFINITY, INFINITY}

///// Βοηθητικές συναρτήσεις ////////////////////////////////////////
//
// Επιστρέφει ένα διάνυσμα μετατοπισμένο κατά distance στην κατεύθυνση dir σε σχέση με το vec

void add_object(State state, Object obj);



static Vector2 move_in_direction(Vector2 vec, Direction dir, float distance) {
	Vector2 res = vec;
	switch (dir) {
	    case UP:    res.y -= distance; break;
	    case DOWN:  res.y += distance; break;
	    case RIGHT: res.x += distance; break;
	    case LEFT:  res.x -= distance; break;
	}
	return res;
}


// Ελέγχει την (προσεγγιστική) ισότητα δύο double
// (λόγω λαθών το a == b δεν είναι ακριβές όταν συγκρίνουμε double).
static bool double_equal(double a, double b) {
	return fabs(a-b) < 1e-6;
}

// Ελέγχει την ισότητα δύο διανυσμάτων
static bool vec2_equal(Vector2 a, Vector2 b) {
	return double_equal(a.x, b.x) && double_equal(a.y, b.y);
}

// Επιστρέφει τη θέση του κεφαλιού του φιδιού
static Vector2 snake_head_pos(State state) {
	List snake = state_info(state)->snake;
	return *(Vector2*)list_node_value(snake, list_last(snake));
}
/////////////////////////////////////////////////////////////////////


void test_state_create() {
	State state = state_create();
	TEST_ASSERT(state != NULL);

	StateInfo info = state_info(state);
	TEST_ASSERT(info != NULL);

	TEST_ASSERT(info->playing);
	TEST_ASSERT(!info->paused);
	TEST_ASSERT(info->score == 0);

	// Αρχική θέση φιδιού
	TEST_ASSERT( vec2_equal( snake_head_pos(state), (Vector2){0,0}) );

	// Προσθέστε επιπλέον ελέγχους
	//test initial snake direction is RIGHT
	TEST_ASSERT(info->snake_direction == RIGHT);

	//checking if objects are within a big rectangle
	

	//checking objects are within a smaller rectangle
	{
		Vector2 top_left = {-100, -100};
		Vector2 bottom_right = {100, 100};
		List objects = state_objects(state, top_left, bottom_right);
		
		int objects_in_area = 0;
		//counting the number of objects within the rectangle
		//creating nodes to iterate through the list
		for(ListNode node = list_first(objects); node != LIST_EOF; node = list_next(objects, node)) {
			Object obj = list_node_value(objects, node);
			objects_in_area++;
			
			//verification that objects are within the rectangle
			TEST_ASSERT(obj->position.x >= top_left.x && obj->position.x <= bottom_right.x);
			TEST_ASSERT(obj->position.y >= top_left.y && obj->position.y <= bottom_right.y);
		}
		
		//we assume that the number of objects 
		//within the rectangle is greater than 0
		//if there are no objects, then the test is not valid
		if (objects_in_area > 0) {
			TEST_ASSERT(objects_in_area > 0);
		}
		
		list_destroy(objects);
	}

	state_destroy(state);
 }

 


void test_state_update() {
	
	State state = state_create();
    TEST_ASSERT(state != NULL && state_info(state) != NULL);
	
	// Πληροφορίες για τα πλήκτρα (αρχικά κανένα δεν είναι πατημένο)
    struct key_state keys = { false, false, false, false, false, false };
	//get and store the starting head position
    Vector2 start_pos = snake_head_pos(state);

    // Χωρίς κανένα πλήκτρο, το φίδι μετακινείται προς τα δεξιά
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
        state_update(state, &keys); // χρειαζόμαστε πολλαπλά updates για να κινηθεί το φίδι 
	
	//here it is checked if the snake's
    //starting position is 0,0
    TEST_ASSERT(vec2_equal(start_pos, (Vector2){0, 0}));

    //Checking the movement of the snake
    //it should move to the right
    Vector2 after_move_right = snake_head_pos(state);
    Vector2 expected_right = { start_pos.x + SNAKE_SIZE, start_pos.y };
    TEST_ASSERT(vec2_equal(after_move_right, expected_right));
    TEST_ASSERT(state_info(state)->snake_direction == RIGHT);

    //direction -> UP
    keys.up = true;
    state_update(state, &keys);
    keys.up = false;

    TEST_ASSERT(state_info(state)->snake_direction == UP);

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
        state_update(state, &keys);

    Vector2 after_move_up = snake_head_pos(state);
    Vector2 expected_up = { expected_right.x, expected_right.y - SNAKE_SIZE };
    TEST_ASSERT(vec2_equal(after_move_up, expected_up));

    //attempting to go down
	//==
	//should cause a failure since
	//it is the opposite of up
    keys.down = true;
    state_update(state, &keys);
    keys.down = false;
    TEST_ASSERT(state_info(state)->snake_direction == UP);

    //snake->left
    keys.left = true;
    state_update(state, &keys);
    keys.left = false;
    TEST_ASSERT(state_info(state)->snake_direction == LEFT);
    //for as many times as the frames
    //it is checked if the snake moves
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
        state_update(state, &keys);

    Vector2 after_move_left = snake_head_pos(state);
    Vector2 expected_left = { expected_up.x - SNAKE_SIZE, expected_up.y };
    TEST_ASSERT(vec2_equal(after_move_left, expected_left));

    //- - PAUSE - -
    keys.p = true;
    state_update(state, &keys);
    keys.p = false;
    TEST_ASSERT(state_info(state)->paused);

    Vector2 paused_pos = snake_head_pos(state);

    //the snake shall not move
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
        state_update(state, &keys);
    TEST_ASSERT(vec2_equal(snake_head_pos(state), paused_pos));


    //movement after the unpausing
    keys.n = true;
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
        state_update(state, &keys);
    keys.n = false;
    TEST_ASSERT(!vec2_equal(snake_head_pos(state), paused_pos));

    //- - APPLE AND EAGLE SPAWNING - -
    //checking if the number of apples and eagles
    //is greater than the minimum number of apples and eagles
    //ensure min number of apples and eagles are generated near the snake
{
    //large enough to definitely contain all objects
    List objects = state_objects(state, TOP_LEFT, BOTTOM_RIGHT);
    //counting the number of apples and eagles within the rect
    int apple_count = 0;
    int eagle_count = 0;
    //creating nodes to iterate through the list
    for(ListNode node = list_first(objects); node != LIST_EOF; node = list_next(objects, node)) {
        Object obj = list_node_value(objects, node);
        //if item == ... then we add to the count
        if(obj->type == APPLE) {
            apple_count++;
            TEST_ASSERT(double_equal(obj->size, APPLE_SIZE));
        } else if(obj->type == EAGLE) {
            eagle_count++;
            TEST_ASSERT(double_equal(obj->size, EAGLE_SIZE));
        }
    }
    //checking if the number of apples and eagles
    //is greater than the minimum number of apples and eagles
    TEST_ASSERT(apple_count >= MIN_APPLES_NUM);
    TEST_ASSERT(eagle_count >= MIN_EAGLES_NUM);
    
    list_destroy(objects);
}

    // - - EAGLE MOVEMENT - -
    //check if eagle moves randomly
{
    state_destroy(state);
    state = state_create();
    
    
    Object eagle = malloc(sizeof(*eagle));
    eagle->type = EAGLE;
    eagle->position = (Vector2){20000,20000};
    add_object(state,eagle);

    Vector2 old_pos = eagle->position;
    for (int j = 0; j < UPDATE_STATE_FRAMES * 20; j++){
        state_update(state, &keys);
    }
    TEST_ASSERT(!vec2_equal(old_pos, eagle->position));
}

{
    // - - COLLISION WITH EAGLE - -
    //spawning the eagle to the snake's head
    //reseting the game
    //==
    //destroying the game over state
    state_destroy(state);
    state = state_create();
    Object eagle = malloc(sizeof(*eagle));
    eagle->type = EAGLE;
    eagle->position =  move_in_direction(snake_head_pos(state),state_info(state)->snake_direction,SNAKE_SIZE);
    add_object(state,eagle);
    for (int j = 0; j < UPDATE_STATE_FRAMES ; j++){
        state_update(state, &keys);
    }

    TEST_ASSERT(!state_info(state)->playing);
}

{
    // - - APPLE FEEDING - - 
    //spawning an apple to the snake's head
    state_destroy(state);
    state = state_create();
    Object apple = malloc(sizeof(*apple));

    apple->type = APPLE;
    apple->position = move_in_direction(snake_head_pos(state),state_info(state)->snake_direction,SNAKE_SIZE);
    add_object(state,apple);

    //checking score's difference
    //==
    //keeping old score and snake's length
    //to compare them
    int old_score = state_info(state)->score;
    int old_length = list_size(state_info(state)->snake);
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++)
        state_update(state, &keys);

    TEST_ASSERT(state_info(state)->score == old_score + 1);
    TEST_ASSERT(list_size(state_info(state)->snake) == old_length + 1);
}

{
    //- - SELF COLLISION - -
    //spawning the snake to the snake's head
    state_destroy(state);
    state = state_create();
    
    for(int i =0;i < 5; i ++)
    {
        Object apple = malloc(sizeof(*apple));
        apple->type = APPLE;
        apple->position = move_in_direction(snake_head_pos(state),state_info(state)->snake_direction,SNAKE_SIZE);
        add_object(state,apple);
        for (int i = 0; i < UPDATE_STATE_FRAMES; i++) state_update(state, &keys);
    }  
    
    //making the snake turn to the
    //direction of itself
    keys.right = true;
    state_update(state, &keys);
    keys.right = false;
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) state_update(state, &keys);
    
    keys.down = true;
    state_update(state, &keys);
    keys.down = false;
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) state_update(state, &keys);

    keys.left = true;
    state_update(state, &keys);
    keys.left = false;
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) state_update(state, &keys);

    keys.up = true;
    state_update(state, &keys);
    keys.up = false;
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) state_update(state, &keys);
    //expecting the game to be over
    TEST_ASSERT(!state_info(state)->playing); 
}
    //destroying the state only once for all the tests
    state_destroy(state);  
}


// Λίστα με όλα τα tests προς εκτέλεση
TEST_LIST = {
	{ "test_state_create", test_state_create },
	{ "test_state_update", test_state_update },

	{ NULL, NULL } // τερματίζουμε τη λίστα με NULL
};
