#include <stdlib.h>
#include <string.h>
#include "hungry_monkey.h"

struct tp_value {   // To store values in treat paths
  int val;          // Num treats gained by reaching this position
  int predecessor;  // The column in the next row down that we came from
};

struct current_state {
    int position;                                           // Monkey's current position
    int call_count;                                         // Counts each time move_monkey called
    struct tp_value treat_paths[FIELD_HEIGHT][FIELD_WIDTH]; // Table that shows max treats for each path
    int optimal_path[FIELD_HEIGHT-1];                       // The optimal path the monkey must follow
    int opt_idx;                                            // Index we are currently in in optimal_path
    int begin;                                              // Monkey begins when first matrix is full
};


struct monkey_action move_monkey(int field[][FIELD_WIDTH], void *monkey_state) {
    struct monkey_action mAction;                           // Action for  monkey to take
    struct current_state *mState;                           // The current state of the monkey

    if (monkey_state == NULL) {                             // Initialize state on first call
        mState = malloc(sizeof(struct current_state));      // Allocate memory for mState
        mState->position = FIELD_WIDTH >> 1;                // Set monkey starting position
        mState->call_count = 0;                             // Initialize the call count    
        mState->begin = 0;                                  // Initialize begin timer
    } else {                                                // On subsequent calls
        mState = (struct current_state *)monkey_state;      // Set mState to monkey_state that was passed in
        mState->call_count++;                               // Increment the call count
        if (mState->begin < FIELD_HEIGHT/2) {               // If the monkey has not begun moving yet
        mState->begin++;                                    // Increment the begin timer
        }   
        
    }
    

    if (mState->call_count == FIELD_HEIGHT/3) {             // Build treat_paths every time 1/3 the field is filled
            mState->call_count = 0;                         // Reset the call count
            mState->opt_idx = FIELD_HEIGHT-2;               // Set opt_idx to row above monkey
        
        for (int i=0; i<FIELD_HEIGHT; i++) {                // Iterate over each entry in treat_paths
           for (int j=0; j<FIELD_WIDTH; j++) {
               mState->treat_paths[i][j].val = 0;           // Set all vals to 0
               mState->treat_paths[i][j].predecessor = 0;   // Set all predecessors to 0
           }
        }
        
        
        for (int i=FIELD_HEIGHT-2; i>=0; i--) {             // Build the treat_paths table bottom-up from row above monkey
            for (int j=0; j<FIELD_WIDTH; j++) {
    
                // Get the max value from reachable cols below
                int max_next = mState->treat_paths[i+1][j].val; // Assume max is is in same col to start
                int max_next_col = j;                           // The column where max_next is stored
                
                // Check left col for max
                if (j > 0 && mState->treat_paths[i+1][j-1].val > max_next) {
                    max_next = mState->treat_paths[i+1][j-1].val;
                    max_next_col = j-1;
                }
                
                // Check right col for max
                if (j < FIELD_WIDTH-1 && mState->treat_paths[i+1][j+1].val > max_next) {
                    max_next = mState->treat_paths[i+1][j+1].val;
                    max_next_col = j+1;
                }
                
                mState->treat_paths[i][j].val = max_next + field[i][j]; // store the value for this position
                mState->treat_paths[i][j].predecessor = max_next_col;   // store the predecessor we came from
            }
        }
                // Now backtrack through the table
                // Find the max value in row 0
                int starting_col = 0;                                   // The col at row 0 we start from
                int current_max = 0;                                    // The current_max value in row 0
                for (int i=0; i<FIELD_WIDTH; i++) {                     // Check every col in row 0
                    if (mState->treat_paths[0][i].val > current_max) {  // If current col has val > current_max
                        current_max = mState->treat_paths[0][i].val;    // Update current_max
                        starting_col = i;                               // Update starting_col
                    }
                }
                
                int current_col = starting_col;                         // Keep track of the current col we are looking at
                // Now follow the predecessors
                for (int i=0; i<FIELD_HEIGHT-1; i++) {                  // From the top to my monkey
                    mState->optimal_path[i] = current_col;              // Store col of predecessor
                    current_col =  mState->treat_paths[i][current_col].predecessor;     // Start from the predecessor next iteration
                }   

    
    }
        
        // NOW MOVE!!
    
        int current_pos = mState->position;                             // Store the monkey's position again
        int next_move = MOVE_FWD;                                       // Default move is to stay in place
          
        if (mState->begin >= FIELD_HEIGHT/2) {                          // Don't move until half field filled
            if (mState->optimal_path[mState->opt_idx] > current_pos) {  // If next move to the right of current pos
                mState->position++;                                     // Move right
                next_move = MOVE_RIGHT;
            }
            
            else if (mState->optimal_path[mState->opt_idx] < current_pos) { // If next move is left
                mState->position--;                                         // Move left
                next_move = MOVE_LEFT;      
           
            }
           
            mState->opt_idx--;                                              // Point to next col in the optimal path
        }
        
        mAction.move = next_move;                                           // Set the move
        mAction.state = mState;                                             // Set the state
        return mAction;                                                     // Return the action
}

