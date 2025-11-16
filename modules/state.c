//state.c

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "ADTVector.h"
#include "ADTList.h"
#include "state.h"


// Οι ολοκληρωμένες πληροφορίες της κατάστασης του παιχνιδιού.
// Ο τύπος State είναι pointer σε αυτό το struct, αλλά το ίδιο το struct
// δεν είναι ορατό στον χρήστη.

struct state {
	Vector objects;			// περιέχει στοιχεία Object (μήλα, αετοί)
	struct state_info info;	// Γενικές πληροφορίες για την κατάσταση του παιχνιδιού
	int frame_counter;      // Μετρητής frames
};


// Bοηθητικές συναρτήσεις /////////////////////////////////////////////////////////////////////////////////
//
// Δημιουργεί και επιστρέφει ένα αντικείμενο
static Object create_object(ObjectType type, Vector2 position, double size, Direction direction) {
	Object obj = malloc(sizeof(*obj));
	obj->type = type;
	obj->position = position;
	obj->size = size;
	obj->direction = direction;
	return obj;
}

// Δημιουργεί και επιστρέφει ένα διάνυσμα
static Vector2* create_vector(Vector2 value) {
	Vector2* res = malloc(sizeof(*res));
	*res = value;
	return res;
}

// Επιστρέφει ένα διάνυσμα μετατοπισμένο κατά distance στην κατεύθυνση dir σε σχέση με το vec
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

// Επιστρέφει τη θέση του κεφαλιού του φιδιού
static Vector2 snake_head_pos(List snake) {
	return *(Vector2*)list_node_value(snake, list_last(snake));
}

// Επιστρέφει έναν τυχαίο πραγματικό αριθμό στο διάστημα [min,max]
static double randf(double min, double max) {
	return min + (double)rand() / RAND_MAX * (max - min);
}

// Επιστρέφει έναν τυχαίο ακέραιο αριθμό στο διάστημα [min,max]
static int randi(int min, int max) {
	return min + rand() % (max - min + 1);
}

// Δημιουργεί num αντικείμενα σε τυχαία απόσταση από το φίδι, και με τυχαία κατεύθυνση κίνησης
static void add_random_objects(State state, ObjectType type, int num) {
	Vector2 head_pos = snake_head_pos(state->info.snake);
   
	for (int i = 0; i < num; i++) {
	    // Τυχαία θέση και κατεύθυνση
	    Vector2 position = move_in_direction(head_pos, randi(0, 3), randf(MIN_DIST, MAX_DIST));
	    Direction dir = randi(0, 3);

	    int size = type == APPLE ? APPLE_SIZE : EAGLE_SIZE;
	    Object obj = create_object(type, position, size, dir);
	    vector_insert_last(state->objects, obj);
	}
}
/////////////////////////////////////////////////////////////////////////////////////////////////////


// Δημιουργεί και επιστρέφει την αρχική κατάσταση του παιχνιδιού

State state_create() {
	// Δημιουργία του state
	State state = malloc(sizeof(*state));

	// Γενικές πληροφορίες
	state->info.playing = true;			// Το παιχνίδι ξεκινάει αμέσως
	state->info.paused = false;			// Χωρίς να είναι paused
	state->info.score = 0;				// Αρχικό σκορ 0
	state->frame_counter = 0;			// Αρχικό frame 0

	// Δημιουργούμε το φίδι
	state->info.snake = list_create(free);													// αυτόματη αποδέσμευση μνήμης
	list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){0, 0}));			// κεφάλι
	list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){-SNAKE_SIZE, 0}));// ουρά

	state->info.snake_direction = RIGHT;	// Αρχική κίνηση προς τα δεξιά

	// Δημιουργούμε το vector των αντικειμένων, και προσθέτουμε αντικείμενα
	state->objects = vector_create(0, NULL);

	add_random_objects(state, APPLE, MIN_APPLES_NUM);
	add_random_objects(state, EAGLE, MIN_EAGLES_NUM);

	return state;
}

void add_object(State state, Object obj){
	vector_insert_last(state->objects,obj);
}

// Επιστρέφει τις βασικές πληροφορίες του παιχνιδιού στην κατάσταση state

StateInfo state_info(State state) {
    //return the address of the info member
    return &state->info;
}

// Επιστρέφει μια λίστα με όλα τα αντικείμενα του παιχνιδιού στην κατάσταση state,
// των οποίων η θέση position βρίσκεται εντός του παραλληλογράμμου με πάνω αριστερή
// γωνία top_left και κάτω δεξιά bottom_right.

List state_objects(State state, Vector2 top_left, Vector2 bottom_right) {
	//creating the list
	List res = list_create(NULL);
	//checking whether ALL the objects
	//are within the rectangle
	for (int i = 0;i < vector_size(state->objects); i++) {
		//using vector_get_at to get the object 
		Object oby = vector_get_at(state->objects, i);
		
		Vector2 poz = oby->position;
		//checking if the object is within the rectangle
		//if it is, insert it in the list
		if(poz.x >= top_left.x && poz.x <= bottom_right.x && poz.y >= top_left.y && poz.y <= bottom_right.y) {
			list_insert_next(res, LIST_BOF, oby);
		}
	}
	return res;
}

// Ενημερώνει την κατάσταση state του παιχνιδιού μετά την πάροδο 1 frame.
// Το keys περιέχει τα πλήκτρα τα οποία ήταν πατημένα κατά το frame αυτό.

void state_update(State state, KeyState keys) {
	
	//-----------------------------------------
	//KEYS
	//Checking the keys pressed
	//==
	//PAUSE/RESTART
	
	if(!state->info.playing){
		if(keys->enter){
			//reseting the game
			state_destroy(state);
			state = state_create();
		}
		return;
	}

	//checking for possible pause
	if (keys->p)
		state->info.paused = true;
	if (state->info.paused && !keys->n)
		return; 


	//Checking the keys pressed
	//==
	//Checking the direction of the snake


	//if the key pressed is up
	//whilst the direction ISNT down
	//snake shall go up
	if(keys->up && state->info.snake_direction != DOWN)
		state->info.snake_direction = UP;
	//same for down
	if(keys->down && state->info.snake_direction != UP)
		state->info.snake_direction = DOWN;
	//same for right
	if(keys->right && state->info.snake_direction != LEFT)
		state->info.snake_direction = RIGHT;
	//same for left
	if(keys->left && state->info.snake_direction != RIGHT)
		state->info.snake_direction = LEFT;

	//-----------------------------------------

	//Updating the frame counter
	state->frame_counter++;

	//-----------------------------------------
	//MOVEMENT
	//Check the movement for every frame update

	//Checking if the snake is not moving
	if (state->frame_counter % UPDATE_STATE_FRAMES == 0)
	{
		//removing the tail
		list_remove_next(state->info.snake,LIST_BOF);

		//moving the snake's body
		//==
		//last_ keeps the last node of the snake
		//and we are going to move it to the position
		//of the head of the snake
		ListNode last_ = list_last(state->info.snake);
		//tempo keeps the position of the last node
		Vector2* tempo = list_node_value(state->info.snake, last_);
		Vector2* headcopy = malloc(sizeof(*headcopy));
		*headcopy = move_in_direction(*tempo, state->info.snake_direction, SNAKE_SIZE);
		//we instead of moving the last node
		//insert the last node to the position of the head
		list_insert_next(state->info.snake,last_,headcopy);
	}

	
	/* HERE ARE OLD IMPLEMENTATIONS O(N) 
	
	//keeping the previous position of the snake
	//==
	//previous nodes of list
	
	Vector2 p_poz[length];
	ListNode node = list_first(state->info.snake);
	for (int i = 0; i < length; i++) {
		p_poz[i] = *(Vector2*)list_node_value(state->info.snake, node);
		node = list_next(state->info.snake, node);
	}

	//moving the snake's body
	//==
	//moving the the nodes of the snake
	//to the previous position of the next node
	node = list_first(state->info.snake);
	for (int i = 0; i < length - 1; i++) {
		Vector2* vec3 = list_node_value(state->info.snake, node);
		*vec3 = p_poz[i + 1];
		node = list_next(state->info.snake, node);
	}

	//moving the snake's head towards
	//that direction
	Vector2* head = list_node_value(state->info.snake, list_last(state->info.snake));
	*head = move_in_direction(p_poz[length - 1], state->info.snake_direction, SNAKE_SIZE); */



	//- - SNAKE MOVEMENT - -
	// THE O(1) implementation 
	//more specifically we make use of the fact
	//that we have an easy way to access
	//the head node and the tail node of the snake
	//==
	//the first and last node of the list :D


	

	//one apple a day keeps the snake away
	//counting the items positioned near the head 
	//of the snake
	
	//creating variables that shall count
	//the number of items
	Vector2 head_poz = snake_head_pos(state->info.snake);
	int apples = 0; 
	int eagles = 0;

	for (int j = 0; j<vector_size(state->objects);j++){
		Object oby = vector_get_at(state->objects,j);
		//keeping in a variable the 
		//horizontal position and vertical
		if (oby->type == APPLE) {
            float dx = oby->position.x - head_poz.x;
            float dy = oby->position.y - head_poz.y;
            float distance =dx*dx + dy*dy;
			if (distance <= MAX_DIST*MAX_DIST) {
                apples++;
            }
		} else if (oby->type == EAGLE) {
			float dx = oby->position.x - head_poz.x;
			float dy = oby->position.y - head_poz.y;
			float distance = dx*dx + dy*dy;
			if (distance <= MAX_DIST*MAX_DIST) {
				eagles++;
			}
		}		
	}

	//adding up to the number of items
	//that should be there but are not
	if(eagles < MIN_EAGLES_NUM){
		add_random_objects(state, EAGLE, MIN_EAGLES_NUM - eagles);
	}
	
	if (apples < MIN_APPLES_NUM) {
		add_random_objects(state, APPLE, MIN_APPLES_NUM - apples);
	}

	//random movement and speed of the eagles

	if(state->frame_counter % UPDATE_STATE_FRAMES == 0){
	for(int i = 0; i<vector_size(state->objects);i++){
		Object oby = vector_get_at(state->objects,i);
		if (oby->type!= EAGLE) {
			continue;
		}

		//checking the case where the eagle turns
		//==
		//changes direction

		//using rand because i dont know how
		//to implement it in a different way kasiofmasof
		//(HOW DOES RAND WORK HOLY SSSSSH)
		//0 to 1 because its fun that way ,
		//50% chance of changing direction
		if (randf(0,1)<EAGLE_TURN_PROB){
			//0,3 since there are 4 possible directions
			//1. up, 2. down, 3. left, 4. right
			oby->direction = randi(0,3);
		}

		//implementing new direction movement
		oby->position = move_in_direction(oby->position, oby->direction, EAGLE_SPEED);
	}
}

	//- - COLLISION CHECK - -
	//collision with eagle
	//==
	//GAME OVER
	for (int i=0; i <vector_size(state->objects);i++){
		Object oby = vector_get_at(state->objects,i);
		if (oby->type != EAGLE) 
			continue;
		//checking if they collide
		//if they do, GAME OVER
		for (ListNode j = list_first(state->info.snake);
			j != LIST_EOF;
			j = list_next(state->info.snake,j))
		{
			Vector2* position = list_node_value(state->info.snake,j);
			if (CheckCollisionCircles(*position, SNAKE_SIZE / 2, oby->position, 
				EAGLE_SIZE / 2)) {
				state->info.playing = false;
				return;
			}
		}
	}
	
	//collision with itself
	//==
	//GAME OVER
	//going to the next node to check
	//EVERY NODE of the snake's body
	Vector2 head_pos = snake_head_pos(state->info.snake);
	for (ListNode nodee = list_first(state->info.snake);
		nodee != list_last(state->info.snake);
		nodee = list_next(state->info.snake, nodee)) 
	{
		Vector2* poz = list_node_value(state->info.snake, nodee);
		//if the position of the head of the snake 
		//equals to the position of ANY node,
		//then they collided leading to a
		//GAME OVER
		if ((fabs(poz->x-head_pos.x) < 1e-6) && (fabs(poz->y-head_pos.y) < 1e-6)) {
			state->info.playing = false;
			return;
		}
	}
	
	//- - APPLE FEEDING CHECK - -
	//collision with apple
	//==
	//BONUS POINT
	//===
	//enlargement of the snake

	for (int i=0; i<vector_size(state->objects);i++) {
		Object oby = vector_get_at(state->objects, i);
		if (oby->type != APPLE) 
			continue;
		if (CheckCollisionCircles(head_pos, SNAKE_SIZE / 2, oby->position, APPLE_SIZE / 2)) {
			//adding to the score
			state->info.score++;

			//deleting the apple since its been eaten
			int last_index = vector_size(state->objects) - 1;
			if (i != last_index) {
				Object temp = vector_get_at(state->objects, last_index);
				vector_set_at(state->objects, i, temp);
			}
			vector_remove_last(state->objects);
			i--;
			//the index shall be decreased since the apple does not exist

			//adding a new head/ node
			//WITHOUT moving the body
			//==
			//keeping the position of the body
			//snake's body shall not move  !!!
			Vector2 new_head = move_in_direction(head_pos, state->info.snake_direction, SNAKE_SIZE);
			list_insert_next(state->info.snake, list_last(state->info.snake), create_vector(new_head));
		}
	}
}

// Καταστρέφει την κατάσταση state ελευθερώνοντας τη δεσμευμένη μνήμη.

void state_destroy(State state) {
	if (state == NULL) 
		return; 
	//free dynamically allocated components of the state
	if (state->info.snake) 
		list_destroy(state->info.snake);
	
	if (state->objects) 
		vector_destroy(state->objects);

	//pther dynamic memory allocations associated with the state
	//free the state structure itself
	free(state);  
}
