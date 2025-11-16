
-------
# Snek

*A game written by Maria Marinou, sdi2400223.*

## What is the Snek Game?

# State.c
State.c is a program written in .c where the state of the game is programmed and designed. As the program, any changes regarding gameplay and UI is done there.

## **Functions Used**
### state_info function
It simply return the basic info of the game. That info being : the state of the game (is it currently running? Paused?), the score of the player, the list that plays the role of the snake and more. 
It makes updating the game possible, allowing the User's Interface to update constantly.

### state_object function
It filters out all the objects used in the game, returning only those contained in a imaginary rectangle. That rectangle plays the role of the *screen*. That way, the programer is allowed to easily tweak and add objects within the screen, providing an invisible border for the snake/eagle and apples to not surpass.

### state_update function
Crucial function that is checked for every frame of the game. 
- This function contains all the pressed buttons == every move that the player makes, and updates the state of the snake

- It moves the snake and adds to the end of it a brand new head (freaky), adding to the size of it while removing that head from the list

- It moves other objects such as the eagles.

- It checks for any possible collisions. More specifically, if the snake collides with an apple, the score goes up and the snake grows bigger
- whilst if the snake collides with an eagle, it causes an automatic game over , updating the state of the game to false.

- It adds to the frame counter when any move happens

# State_test.c
State_test.c is a program that works as an automatic debuger. Using state_test.c allows the programer to make sure that his code works and all the necessary segments of the code are implemented correctly
## **Functions Used**
### test_state_created
This function checks a plethora of implementations made at the beginning of the game loop:
### it checks if:
- The initial direction of the snake is as it should
- The objects fit within the given border
- The number of eagles and apples are more or equal to the minimum number of obligated objects.
---
### test_state_update
This function checks a plethora of implementations regarding changes done to objects while the game runs:
### it checks if:
- The snake changes its direction correctly
- The pause button works as intended
- The snake collides with :
1. APPLES
2. EAGLES
3. ITSELF 
if so, it checks if the intended effects take place (score,snake size, game state)


# State_alt.c 
works with vectors to make access of items faster and more efficient. it avoids slow iteration and makes everything faster [O(1) complexity rather that state.c's original O(n) complexity)]. 

# Game.c 
works as the base of the game. Game.c is the program that utilizes the game loop and makes sure everything runs when it should run. it take info from interface.

# Interface.c
is used to provide visualization for the game. it draws the characters and the window to which they move.