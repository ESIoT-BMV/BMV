#include <stdatomic.h>

#include "application.h"

/**
 * @brief Static global variable: limits extern possible changes.
 * Should ALWAYS be obtained USING get_state_machine
 */

static _Atomic(StateMachine_t) sm = ATOMIC_VAR_INIT(((StateMachine_t){
    .tag = 0, .state = STATE_SHUTDOWN, .ctx = 0, .state_handler = 0}));

/**
 * @brief Check whether the state machine has been initialized
 */

/**
 * @brief Array regarding to appropriate handlers for each state
 * machine state
 */

void state_shutdown_handler(StateMachine_t *, Ctx_t);
void state_backward_drive_handler(StateMachine_t *, Ctx_t);
void state_forward_drive_handler(StateMachine_t *, Ctx_t);
void state_idle_handler(StateMachine_t *, Ctx_t);
void state_neutral_handler(StateMachine_t *, Ctx_t);
void state_brake_handler(StateMachine_t *, Ctx_t);

void (*state_handlers[])(StateMachine_t *, Ctx_t) = {
    state_shutdown_handler,      state_backward_drive_handler,
    state_forward_drive_handler, state_idle_handler,
    state_neutral_handler,       state_brake_handler};

/**
 * @brief Set the state machine safely with a CAS operation
 * @param _curr_sm The current state machine
 * @param _state The new machine state
 * @param _ctx Context, the car situation. @ref fsm.h for attributes
 * @return 1 if CAS is successful, 0 otherwise
 */
int set_state_machine(StateMachine_t *_curr_sm, State_t _state, Ctx_t _ctx) {

  StateMachine_t expected = *_curr_sm;

  StateMachine_t new_sm = {
      .tag = (_curr_sm->tag) == INT16_MAX ? 0 : (_curr_sm->tag) + 1,
      .state = _state,
      .ctx = _ctx,
      .state_handler = state_handlers[_state],
  };

  return atomic_compare_exchange_strong(&sm, &expected, new_sm);
}

/**
 * @brief Read the current state machine
 * @return The current state machine
 */
StateMachine_t get_state_machine(void) {
  StateMachine_t current_sm = atomic_load(&sm);

  return current_sm;
}

/**
 * @brief Updates the context of the current state of the state machine
 * @param _ctx The new context. @ref fsm.h for additional details
 */
void run_state_handler(StateMachine_t *_curr_sm, Ctx_t _ctx) {
  _curr_sm->state_handler(_curr_sm, _ctx);
}

/**
 * @brief State handlers, provide calculations when the state does not
 * change
 */

/**
 * @brief Shutdown state handler: state will be changed if necessary
 * @param _ctx The new context to assign to the current state
 */
void state_shutdown_handler(StateMachine_t *_curr_sm, Ctx_t _ctx) {

  // Check if state needs to move to STATE_IDLE or STATE_BREAK

  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm == MIN_RPM && _ctx.vel == 0.0f && _ctx.gas >= 0.0f) {
    Ctx_t new_ctx = {.start_button = _ctx.start_button,
                     .gear = _ctx.gear,
                     .rpm = _ctx.rpm,
                     .vel = _ctx.vel,
                     .gas = _ctx.gas,
                     .brake = _ctx.brake,
                     .blinker = BLINKER_OFF};

    if (_ctx.brake == 0.0f) {
      set_state_machine(_curr_sm, STATE_IDLE, new_ctx);
      return;
    } else if (_ctx.brake > 0) {
      set_state_machine(_curr_sm, STATE_BRAKE, new_ctx);
      return;
    }
  }

  /**
   *  State has to remain to STATE_SHUTDOWN. Check if the current
   *  context is compatible
   */

  if (_curr_sm->ctx.start_button != BUTTON_OFF ||
      _curr_sm->ctx.gear != GEAR_N || _curr_sm->ctx.rpm != 0 ||
      _curr_sm->ctx.vel != 0.0f || _curr_sm->ctx.gas != 0.0f ||
      _curr_sm->ctx.brake != 0.0f || _curr_sm->ctx.blinker != BLINKER_OFF) {
    Ctx_t new_ctx = {.start_button = BUTTON_OFF,
                     .gear = GEAR_N,
                     .rpm = 0,
                     .vel = 0.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = BLINKER_OFF};
    set_state_machine(_curr_sm, STATE_SHUTDOWN, new_ctx);
  }
}

/**
 * @brief Backward drive state handler
 */
void state_backward_drive_handler(StateMachine_t *_curr_sm, Ctx_t _ctx) {

  /**
   * Check if state needs to change from STATE_BACKWARD_DRIVE to STATE_SHUTDOWN
   */
  if (_ctx.start_button == BUTTON_OFF || _ctx.rpm < MIN_RPM) {
    Ctx_t new_ctx = {.start_button = BUTTON_OFF,
                     .gear = GEAR_N,
                     .rpm = 0,
                     .vel = 0.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = BLINKER_OFF};
    set_state_machine(_curr_sm, STATE_SHUTDOWN, new_ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_BACKWARD_DRIVE to STATE_BRAKE
   */

  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_R &&
      _ctx.rpm >= MIN_RPM && _ctx.vel >= 0.0f && _ctx.gas >= 0.0f &&
      _ctx.brake > 0.0f) {
    set_state_machine(_curr_sm, STATE_BRAKE, _ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_BACKWARD_DRIVE to STATE_IDLE
   * or STATE_NEUTRAL
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.gas >= 0.0f && _ctx.brake == 0.0f) {
    if (_ctx.vel == 0.0f) {
      set_state_machine(_curr_sm, STATE_IDLE, _ctx);
      return;
    } else if (_ctx.vel > 0.0f) {
      set_state_machine(_curr_sm, STATE_NEUTRAL, _ctx);
      return;
    }
  }

  /**
   * Check if the new context is compatible with STATE_BACKWARD_DRIVE
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_R &&
      _ctx.rpm >= MIN_RPM && _ctx.vel > 0.0f && _ctx.gas >= 0.0f &&
      _ctx.brake == 0.0f) {
    set_state_machine(_curr_sm, STATE_BACKWARD_DRIVE, _ctx);
    return;
  }

  /**
   * Check if the current context is compatible with STATE_BACKWARD_DRIVE
   */
  if (_curr_sm->ctx.start_button != BUTTON_ON || _curr_sm->ctx.gear != GEAR_R ||
      _curr_sm->ctx.rpm < MIN_RPM || _curr_sm->ctx.vel <= 0.0f ||
      _curr_sm->ctx.gas < 0.0f || _curr_sm->ctx.brake != 0.0f) {
    Ctx_t new_ctx = {.start_button = BUTTON_ON,
                     .gear = GEAR_N,
                     .rpm = MIN_RPM,
                     .vel = 1.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = _curr_sm->ctx.blinker};
    set_state_machine(_curr_sm, STATE_BACKWARD_DRIVE, new_ctx);
  }
}

/**
 * @brief Forward drive state handler
 */
void state_forward_drive_handler(StateMachine_t *_curr_sm, Ctx_t _ctx) {

  /**
   * Check if state needs to change from STATE_FORWARD_DRIVE to STATE_SHUTDOWN
   */
  if (_ctx.start_button == BUTTON_OFF || _ctx.rpm < MIN_RPM) {
    Ctx_t new_ctx = {.start_button = BUTTON_OFF,
                     .gear = GEAR_N,
                     .rpm = 0,
                     .vel = 0.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = BLINKER_OFF};
    set_state_machine(_curr_sm, STATE_SHUTDOWN, new_ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_FORWARD_DRIVE to STATE_BRAKE
   */

  if (_ctx.start_button == BUTTON_ON && _ctx.gear > GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.vel >= 0.0f && _ctx.gas >= 0.0f &&
      _ctx.brake > 0.0f) {
    set_state_machine(_curr_sm, STATE_BRAKE, _ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_FORWARD_DRIVE to STATE_IDLE
   * or STATE_NEUTRAL
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.gas >= 0.0f && _ctx.brake == 0.0f) {
    if (_ctx.vel == 0.0f) {
      set_state_machine(_curr_sm, STATE_IDLE, _ctx);
      return;
    } else if (_ctx.vel > 0.0f) {
      set_state_machine(_curr_sm, STATE_NEUTRAL, _ctx);
      return;
    }
  }

  /**
   * Check if the new context is compatible with STATE_FORWARD_DRIVE
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear > GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.vel > 0.0f && _ctx.gas >= 0.0f &&
      _ctx.brake == 0.0f) {
    set_state_machine(_curr_sm, STATE_FORWARD_DRIVE, _ctx);
    return;
  }

  /**
   * Check if the current context is compatible with STATE_FORWARD_DRIVE
   */
  if (_curr_sm->ctx.start_button != BUTTON_ON || _curr_sm->ctx.gear <= GEAR_N ||
      _curr_sm->ctx.rpm < MIN_RPM || _curr_sm->ctx.vel <= 0.0f ||
      _curr_sm->ctx.gas < 0.0f || _curr_sm->ctx.brake != 0.0f) {
    Ctx_t new_ctx = {.start_button = BUTTON_ON,
                     .gear = GEAR_N,
                     .rpm = MIN_RPM,
                     .vel = 1.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = _curr_sm->ctx.blinker};
    set_state_machine(_curr_sm, STATE_FORWARD_DRIVE, new_ctx);
  }
}

/**
 * @brief Idle state handler
 */
void state_idle_handler(StateMachine_t *_curr_sm, Ctx_t _ctx) {

  /**
   * Check if state needs to change from STATE_IDLE to STATE_SHUTDOWN
   */

  if (_ctx.start_button == BUTTON_OFF) {
    Ctx_t new_ctx = {.start_button = BUTTON_OFF,
                     .gear = GEAR_N,
                     .rpm = 0,
                     .vel = 0.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = BLINKER_OFF};
    set_state_machine(_curr_sm, STATE_SHUTDOWN, new_ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_IDLE to STATE_BRAKE
   */

  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.vel == 0.0f && _ctx.gas >= 0.0f &&
      _ctx.brake > 0.0f) {
    set_state_machine(_curr_sm, STATE_BRAKE, _ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_IDLE to
   * STATE_BACKWARD_DRIVE or STATE_FORWARD_DRIVE
   */

  if (_ctx.start_button == BUTTON_ON && _ctx.rpm >= MIN_RPM &&
      _ctx.vel == 0.0f && _ctx.gas >= 0.0f && _ctx.brake == 0.0f) {
    if (_ctx.gear == GEAR_R) {
      set_state_machine(_curr_sm, STATE_BACKWARD_DRIVE, _ctx);
      return;
    } else if (_ctx.gear >= GEAR_1 && _ctx.gear <= GEAR_6) {
      set_state_machine(_curr_sm, STATE_FORWARD_DRIVE, _ctx);
      return;
    }
  }

  /**
   * Check if the new context is compatible with STATE_IDLE
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.vel == 0.0f && _ctx.gas >= 0.0f &&
      _ctx.brake == 0.0f) {
    set_state_machine(_curr_sm, STATE_IDLE, _ctx);
    return;
  }

  /**
   *  State has to remain to STATE_IDLE. Check if the current
   *  context is compatible
   */

  if (_curr_sm->ctx.start_button != BUTTON_ON || _curr_sm->ctx.gear != GEAR_N ||
      _curr_sm->ctx.rpm < MIN_RPM || _curr_sm->ctx.vel != 0.0f ||
      _curr_sm->ctx.gas < 0.0f || _curr_sm->ctx.brake != 0.0f) {
    Ctx_t new_ctx = {.start_button = BUTTON_ON,
                     .gear = GEAR_N,
                     .rpm = MIN_RPM,
                     .vel = 0.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = _curr_sm->ctx.blinker};
    set_state_machine(_curr_sm, STATE_IDLE, new_ctx);
  }
}

/**
 * @brief Neutral state handler
 */
void state_neutral_handler(StateMachine_t *_curr_sm, Ctx_t _ctx) {
  /**
   * Check if state needs to change from STATE_NEUTRAL to STATE_SHUTDOWN
   */
  if (_ctx.start_button == BUTTON_OFF) {
    Ctx_t new_ctx = {.start_button = BUTTON_OFF,
                     .gear = GEAR_N,
                     .rpm = 0,
                     .vel = 0.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = BLINKER_OFF};
    set_state_machine(_curr_sm, STATE_SHUTDOWN, new_ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_NEUTRAL to STATE_BRAKE
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.vel > 0.0f && _ctx.gas >= 0.0 &&
      _ctx.brake > 0.0f) {
    set_state_machine(_curr_sm, STATE_BRAKE, _ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_NEUTRAL to STATE_IDLE
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.vel == 0.0f && _ctx.gas >= 0.0 &&
      _ctx.brake == 0.0f) {
    set_state_machine(_curr_sm, STATE_IDLE, _ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_NEUTRAL
   * to STATE_BACKWARD_DRIVE or STATE_FORWARD_DRIVE
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.rpm >= MIN_RPM &&
      _ctx.vel > 0.0f && _ctx.gas >= 0.0f && _ctx.brake == 0.0f) {
    if (_ctx.gear == GEAR_R && _ctx.vel <= MAX_VEL_TO_GEAR_R) {
      set_state_machine(_curr_sm, STATE_BACKWARD_DRIVE, _ctx);
      return;
    } else if (_ctx.gear >= GEAR_1 && _ctx.gear <= GEAR_6) {
      set_state_machine(_curr_sm, STATE_FORWARD_DRIVE, _ctx);
      return;
    }
  }

  /**
   * Check if the new context is compatible with STATE_NEUTRAL
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.rpm >= MIN_RPM &&
      _ctx.vel > 0.0f && _ctx.gas >= 0.0f && _ctx.brake == 0.0f) {
    set_state_machine(_curr_sm, STATE_NEUTRAL, _ctx);
    return;
  }

  /**
   *  State has to remain to STATE_NEUTRAL. Check if the current
   *  context is compatible
   */
  if (_curr_sm->ctx.start_button != BUTTON_ON || _curr_sm->ctx.gear != GEAR_N ||
      _curr_sm->ctx.rpm < MIN_RPM || _curr_sm->ctx.vel <= 0.0f ||
      _curr_sm->ctx.gas < 0.0f || _curr_sm->ctx.brake <= 0.0f) {
    Ctx_t new_ctx = {.start_button = BUTTON_ON,
                     .gear = GEAR_N,
                     .rpm = MIN_RPM,
                     .vel = 1.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = _curr_sm->ctx.blinker};
    set_state_machine(_curr_sm, STATE_NEUTRAL, new_ctx);
    return;
  }
}

/**
 * @brief Brake state handler
 */
void state_brake_handler(StateMachine_t *_curr_sm, Ctx_t _ctx) {

  /**
   * Check if state needs to change from STATE_BRAKE to STATE_SHUTDOWN
   */

  if (_ctx.start_button == BUTTON_OFF || _ctx.rpm < MIN_RPM) {
    Ctx_t new_ctx = {.start_button = BUTTON_OFF,
                     .gear = GEAR_N,
                     .rpm = 0,
                     .vel = 0.0f,
                     .gas = 0.0f,
                     .brake = 0.0f,
                     .blinker = BLINKER_OFF};
    set_state_machine(_curr_sm, STATE_SHUTDOWN, new_ctx);
    return;
  }

  /**
   * Check if state needs to change from STATE_BRAKE to
   * STATE_BACKWARD_DRIVE or STATE_FORWARD_DRIVE
   * or STATE_NEUTRAL
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.rpm >= MIN_RPM &&
      _ctx.vel > 0.0f && _ctx.gas >= 0.0f && _ctx.brake == 0.0f) {
    if (_ctx.gear == GEAR_R) {
      set_state_machine(_curr_sm, STATE_BACKWARD_DRIVE, _ctx);
      return;
    } else if (_ctx.gear >= GEAR_1 && _ctx.gear <= GEAR_6) {
      set_state_machine(_curr_sm, STATE_FORWARD_DRIVE, _ctx);
      return;
    } else if (_ctx.gear == GEAR_N) {
      set_state_machine(_curr_sm, STATE_NEUTRAL, _ctx);
      return;
    }
  }

  /**
   * Check if state needs to change from STATE_BRAKE to STATE_IDLE
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.gear == GEAR_N &&
      _ctx.rpm >= MIN_RPM && _ctx.vel == 0.0f && _ctx.gas >= 0.0f &&
      _ctx.brake == 0.0f) {
    set_state_machine(_curr_sm, STATE_IDLE, _ctx);
    return;
  }

  /**
   *  State has to remain to STATE_BRAKE. Check if the new
   *  context is compatible
   */
  if (_ctx.start_button == BUTTON_ON && _ctx.rpm >= MIN_RPM &&
      _ctx.vel >= 0.0f && _ctx.gas >= 0 && _ctx.brake > 0.0f) {
    set_state_machine(_curr_sm, STATE_BRAKE, _ctx);
    return;
  }

  /**
   *  State has to remain to STATE_BRAKE. Check if the current
   *  context is compatible
   */
  if (_curr_sm->ctx.start_button != BUTTON_ON || _curr_sm->ctx.gear == GEAR_N ||
      _curr_sm->ctx.rpm < MIN_RPM || _curr_sm->ctx.vel < 0.0f ||
      _curr_sm->ctx.gas < 0.0f || _curr_sm->ctx.brake < 0.0f) {
    Ctx_t new_ctx = {.start_button = BUTTON_ON,
                     .gear = _curr_sm->ctx.gear,
                     .rpm = MIN_RPM,
                     .vel = 1.0f,
                     .gas = 0.0f,
                     .brake = 1.0f,
                     .blinker = _curr_sm->ctx.blinker};
    set_state_machine(_curr_sm, STATE_BRAKE, new_ctx);
    return;
  }
}