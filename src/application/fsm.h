#ifndef FSM_H
#define FSM_H

#include <math.h>
#include <stdint.h>

// Structures

typedef enum {
  STATE_SHUTDOWN,
  STATE_BACKWARD_DRIVE,
  STATE_FORWARD_DRIVE,
  STATE_IDLE,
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

typedef struct {
  State_t state;
  Ctx_t ctx;
  void (*state_handler)(Ctx_t);
} StateMachine_t;

// Function declarations

/**
 * @brief Set the state machine safely with a CAS operation
 * @param _state The new machine state
 * @param _ctx Context, the car situation.
 * @return 1 if CAS is successful, 0 otherwise
 */
int set_state_machine(State_t _state, Ctx_t _ctx);

/**
 * @brief Read the current state machine
 * @return The current state machine
 */
StateMachine_t get_state_machine(void);

/**
 * @brief Updates the context of the current state of the state machine
 * @param _ctx The new context.
 */
void run_state_handler(Ctx_t _ctx);

#endif