// state_alt.c

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "ADTVector.h"
#include "ADTList.h"
#include "state.h"


//all the necessary info 
struct state {
    Vector objects;            
    struct state_info info;    
    int frame_counter;         
};

//creating the object
static Object create_object(ObjectType type, Vector2 position, double size, Direction direction) {
    Object obj = malloc(sizeof(*obj));
    obj->type = type;
    obj->position = position;
    obj->size = size;
    obj->direction = direction;
    return obj;
}

//creaTing the vectors
static Vector2* create_vector(Vector2 value) {
    Vector2* res = malloc(sizeof(*res));
    *res = value;
    return res;
}

//vector movement 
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

//movement of the snake's head
static Vector2 snake_head_pos(List snake) {
    return *(Vector2*)list_node_value(snake, list_last(snake));
}

//random number generation
static double randf(double min, double max) {
    return min + (double)rand() / RAND_MAX * (max - min);
}

//creating random integer
static int randi(int min, int max) {
    return min + rand() % (max - min + 1);
}


static void add_random_objects(State state, ObjectType type, int num) {
    Vector2 head_pos = snake_head_pos(state->info.snake);
    
    for (int i = 0; i < num; i++) {
        //random direction
        Vector2 position = move_in_direction(head_pos, randi(0, 3), randf(MIN_DIST, MAX_DIST));
        Direction dir = randi(0, 3);

        int size = type == APPLE ? APPLE_SIZE : EAGLE_SIZE;
        Object obj = create_object(type, position, size, dir);
        vector_insert_last(state->objects, obj);
    }
}


State state_create() {
    State state = malloc(sizeof(*state));
    
    
    state->info.playing = true;
    state->info.paused = false;
    state->info.score = 0;
    state->frame_counter = 0;

    //creating the snake
    state->info.snake = list_create(free);
    list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){0, 0}));  // head
    list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){-SNAKE_SIZE, 0})); 
    state->info.snake_direction = RIGHT; //tail

    
    state->objects = vector_create(0, NULL);

    add_random_objects(state, APPLE, MIN_APPLES_NUM);
    add_random_objects(state, EAGLE, MIN_EAGLES_NUM);

    return state;
}

//
void add_object(State state, Object obj) {
    vector_insert_last(state->objects, obj);
}

//
StateInfo state_info(State state) {
    return &state->info;
}

List state_objects(State state, Vector2 top_left, Vector2 bottom_right) {
    List res = list_create(NULL);
    
   
    for (int i = 0; i < vector_size(state->objects); i++) {
        Object obj = vector_get_at(state->objects, i);
        Vector2 poz = obj->position;
        if (poz.x >= top_left.x && poz.x <= bottom_right.x && poz.y >= top_left.y && poz.y <= bottom_right.y) {
            list_insert_next(res, LIST_BOF, obj);
        }
    }
    return res;
}


void state_update(State state, KeyState keys) {
    if (!state->info.playing) {
        if (keys->enter) {
            state_destroy(state);
            state = state_create();
        }
        return;
    }

    // - - PAUDSE - -
    if (keys->p) state->info.paused = true;
    if (state->info.paused && !keys->n) return;

    // - - SNAKE DIRECTION - -
    if (keys->up && state->info.snake_direction != DOWN) state->info.snake_direction = UP;
    if (keys->down && state->info.snake_direction != UP) state->info.snake_direction = DOWN;
    if (keys->right && state->info.snake_direction != LEFT) state->info.snake_direction = RIGHT;
    if (keys->left && state->info.snake_direction != RIGHT) state->info.snake_direction = LEFT;

    // FRAME COUNTER
    state->frame_counter++;

    // - - SNAKE MOVEMENT - -
    if (state->frame_counter % UPDATE_STATE_FRAMES == 0) {
        list_remove_next(state->info.snake, LIST_BOF);
        ListNode last_ = list_last(state->info.snake);
        Vector2* tempo = list_node_value(state->info.snake, last_);
        Vector2* headcopy = malloc(sizeof(*headcopy));
        *headcopy = move_in_direction(*tempo, state->info.snake_direction, SNAKE_SIZE);
        list_insert_next(state->info.snake, last_, headcopy);
    }

    // - - ADDING OBJECTS RANDOMLY - -
    Vector2 head_pos = snake_head_pos(state->info.snake);
    int apples = 0, eagles = 0;

    for (int j = 0; j < vector_size(state->objects); j++) {
        Object obj = vector_get_at(state->objects, j);
        float dx = obj->position.x - head_pos.x;
        float dy = obj->position.y - head_pos.y;
        float distance = dx * dx + dy * dy;

        if (obj->type == APPLE && distance <= MAX_DIST * MAX_DIST) apples++;
        else if (obj->type == EAGLE && distance <= MAX_DIST * MAX_DIST) eagles++;
    }

    if (eagles < MIN_EAGLES_NUM) add_random_objects(state, EAGLE, MIN_EAGLES_NUM - eagles);
    if (apples < MIN_APPLES_NUM) add_random_objects(state, APPLE, MIN_APPLES_NUM - apples);

    // - - EAGLE MOVEMENT - -
    for (int i = 0; i < vector_size(state->objects); i++) {
        Object obj = vector_get_at(state->objects, i);
        if (obj->type != EAGLE) continue;
        
        if (randf(0, 1) < EAGLE_TURN_PROB) {
            obj->direction = randi(0, 3);
        }
        obj->position = move_in_direction(obj->position, obj->direction, EAGLE_SPEED);
    }

    // - - COLLISION CHECK - -
    // EAGLE VS SNAKE
    for (int i = 0; i < vector_size(state->objects); i++) {
        Object obj = vector_get_at(state->objects, i);
        if (obj->type != EAGLE) continue;

        for (ListNode j = list_first(state->info.snake); j != LIST_EOF; j = list_next(state->info.snake, j)) {
            Vector2* position = list_node_value(state->info.snake, j);
            if (CheckCollisionCircles(*position, SNAKE_SIZE / 2, obj->position, EAGLE_SIZE / 2)) {
                state->info.playing = false;
                return;
            }
        }
    }

    // SNAKE VS SNAKE
    for (ListNode node = list_first(state->info.snake); node != list_last(state->info.snake); node = list_next(state->info.snake, node)) {
        Vector2* poz = list_node_value(state->info.snake, node);
        if (fabs(poz->x - head_pos.x) < 1e-6 && fabs(poz->y - head_pos.y) < 1e-6) {
            state->info.playing = false;
            return;
        }
    }

    // SNAKE VS APPLE
    for (int i = 0; i < vector_size(state->objects); i++) {
        Object obj = vector_get_at(state->objects, i);
        if (obj->type != APPLE) continue;
        
        if (CheckCollisionCircles(head_pos, SNAKE_SIZE / 2, obj->position, APPLE_SIZE / 2)) {
            state->info.score++;
            vector_remove_last(state->objects);
            i--;

            Vector2 new_head = move_in_direction(head_pos, state->info.snake_direction, SNAKE_SIZE);
            list_insert_next(state->info.snake, list_last(state->info.snake), create_vector(new_head));
        }
    }
}


void state_destroy(State state) {
    if (state == NULL) return;
    
    if (state->info.snake) 
        list_destroy(state->info.snake);
    if (state->objects) 
        vector_destroy(state->objects);
    free(state);
}
