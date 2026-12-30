#ifndef FSM_H
#define FSM_H

#include <math.h>
#include <stdint.h>

#define MAX_VEL_TO_GEAR_R 1.0f

// Structures

typedef enum {
  STATE_SHUTDOWN,
  STATE_BACKWARD_DRIVE,
  STATE_FORWARD_DRIVE,
  STATE_IDLE,
  STATE_NEUTRAL,
  STATE_BRAKE
} State_t;

typedef enum {
  GEAR_R,
  GEAR_N,
  GEAR_1,
  GEAR_2,
  GEAR_3,
  GEAR_4,
  GEAR_5,
  GEAR_6
} Gear_t;

typedef enum { BLINKER_OFF, BLINKER_LEFT, BLINKER_RIGHT } Blinker_t;

typedef enum { BUTTON_OFF, BUTTON_ON } StartButton_t;

typedef struct {
  StartButton_t start_button;
  Gear_t gear;
  uint16_t rpm;
  float_t vel;
  float_t gas;
  float_t brake;
  Blinker_t blinker;
} Ctx_t;

typedef struct StateMachine StateMachine_t;

struct StateMachine {
  int16_t tag;   // Prevents ABA problem
  State_t state; // The current state
  Ctx_t ctx;
  void (*state_handler)(
      StateMachine_t *,
      Ctx_t); /** Requires the current state machine and the context to install.
               *  This allow to consider always the same machine from when the
               *  updates start and when it ends
               */
};

// Function declarations

/**
 * @brief Set the state machine safely with a CAS operation
 * @param _curr_sm The current state machine
 * @param _state The new current machine state
 * @param _ctx Context, the car situation.
 * @return 1 if CAS is successful, 0 otherwise
 */
int set_state_machine(StateMachine_t *_curr_sm, State_t _state, Ctx_t _ctx);

/**
 * @brief Read the current state machine
 * @return The current state machine
 */
StateMachine_t get_state_machine(void);

/**
 * @brief Updates the context of the current state of the state machine
 * @param _curr_sm the current state machine
 * @param _ctx The new context.
 */
void run_state_handler(StateMachine_t *_curr_sm, Ctx_t _ctx);

#endif