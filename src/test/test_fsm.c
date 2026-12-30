#include "application.h"

#include "test_files/mocks/mock_embedded.h"
#include "test_files/mocks/unity.h"

void test_cas(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t ctx = {.brake = 0.0f,
               .gas = 0.0f,
               .gear = 0,
               .rpm = 0,
               .vel = 0.0f,
               .blinker = BLINKER_OFF};

  StateMachine_t desired_sm = {
      .ctx = ctx,
      .state = STATE_SHUTDOWN,
      .state_handler = NULL,
  };

  set_state_machine(&curr_sm, STATE_SHUTDOWN, ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_FLOAT(desired_sm.ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_sm.ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_sm.ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_sm.ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_sm.ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_sm.ctx.blinker, obtained_sm.ctx.blinker);
}

/**
 * @brief Test whether the handler of STATE_SHUTDOWN correctly fix an
 * incompatible current context
 */
void test_state_shutdown_fix_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_SHUTDOWN, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, current_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_OFF, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_SHUTDOWN, obtained_sm.state);
}

/**
 * @brief Test whether the state machine moves from STATE_SHUTDOWN TO
 * STATE_IDLE
 */
void test_state_shutdown_to_state_idle(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_SHUTDOWN, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, obtained_sm.state);
}

/**
 * @brief Test whether the state machine moves from STATE_SHUTDOWN TO
 * STATE_BRAKE
 */
void test_state_shutdown_to_state_brake(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_SHUTDOWN, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 10.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BRAKE, obtained_sm.state);
}

void test_state_idle_to_state_shutdown(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_IDLE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_OFF, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_SHUTDOWN, obtained_sm.state);
}

void test_state_idle_to_state_brake(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_IDLE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 10.0f,
                       .brake = 10.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BRAKE, obtained_sm.state);
}

void test_state_idle_to_state_backward_drive(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_IDLE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 10.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BACKWARD_DRIVE, obtained_sm.state);
}

void test_state_idle_to_state_forward_drive(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_IDLE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 10.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_FORWARD_DRIVE, obtained_sm.state);
}

void test_state_idle_update_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_IDLE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 30.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, obtained_sm.state);
}

void test_state_idle_fix_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 10.0f,
                       .gas = -30.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_IDLE, current_ctx);

  curr_sm = get_state_machine();

  run_state_handler(&curr_sm, current_ctx);

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, obtained_sm.state);
}

void test_state_brake_to_state_shutdown(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BRAKE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_OFF, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_SHUTDOWN, obtained_sm.state);
}

void test_state_brake_to_state_backward_drive(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM + 300,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BRAKE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM + 300,
                       .vel = 10.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BACKWARD_DRIVE, obtained_sm.state);
}

void test_state_brake_to_state_forward_drive(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_3,
                       .rpm = MIN_RPM + 300,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BRAKE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_3,
                       .rpm = MIN_RPM + 300,
                       .vel = 10.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_FORWARD_DRIVE, obtained_sm.state);
}

void test_state_brake_to_state_neutral(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_3,
                       .rpm = MIN_RPM + 305,
                       .vel = 15.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BRAKE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 10.0f,
                       .gas = 10.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_NEUTRAL, obtained_sm.state);
}

void test_state_brake_to_state_idle(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM + 305,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BRAKE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 10.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, obtained_sm.state);
}

void test_state_brake_update_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM,
                       .vel = 15.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BRAKE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM,
                       .vel = 10.0f,
                       .gas = 10.0f,
                       .brake = 10.0f,
                       .blinker = BLINKER_RIGHT};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BRAKE, obtained_sm.state);
}

void test_state_brake_fix_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM * -1,
                       .vel = -1.0f,
                       .gas = -30.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_BRAKE, current_ctx);

  curr_sm = get_state_machine();

  run_state_handler(&curr_sm, current_ctx);

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_OFF};

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BRAKE, obtained_sm.state);
}

void test_state_backward_drive_to_state_shutdown(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BACKWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0.0f,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_OFF, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_SHUTDOWN, obtained_sm.state);
}

void test_state_backward_drive_to_state_brake(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BACKWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 10.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BRAKE, obtained_sm.state);
}

void test_state_backward_drive_to_state_neutral(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BACKWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_NEUTRAL, obtained_sm.state);
}

void test_state_backward_drive_to_state_idle(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BACKWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, obtained_sm.state);
}

void test_state_backward_drive_update_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM + 500,
                       .vel = 14.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BACKWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM + 500,
                       .vel = 10.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BACKWARD_DRIVE, obtained_sm.state);
}

void test_state_backward_drive_fix_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM * -1,
                       .vel = -1.0f,
                       .gas = -30.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_BACKWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  run_state_handler(&curr_sm, current_ctx);

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BACKWARD_DRIVE, obtained_sm.state);
}

void test_state_forward_drive_to_state_shutdown(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_2,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_FORWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = 0.0f,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_OFF, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_SHUTDOWN, obtained_sm.state);
}

void test_state_forward_drive_to_state_brake(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_2,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_FORWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_2,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 10.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BRAKE, obtained_sm.state);
}

void test_state_forward_drive_to_state_idle(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_FORWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, obtained_sm.state);
}

void test_state_forward_drive_to_state_neutral(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_BACKWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_NEUTRAL, obtained_sm.state);
}

void test_state_forward_drive_update_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM + 500,
                       .vel = 14.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_FORWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM + 500,
                       .vel = 10.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_FORWARD_DRIVE, obtained_sm.state);
}

void test_state_forward_drive_fix_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_2,
                       .rpm = MIN_RPM * -1,
                       .vel = -1.0f,
                       .gas = -30.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_FORWARD_DRIVE, current_ctx);

  curr_sm = get_state_machine();

  run_state_handler(&curr_sm, current_ctx);

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_FORWARD_DRIVE, obtained_sm.state);
}

void test_state_neutral_to_state_shutdown(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_NEUTRAL, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_OFF,
                       .gear = GEAR_N,
                       .rpm = 0.0f,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_OFF, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_SHUTDOWN, obtained_sm.state);
}

void test_state_neutral_to_state_brake(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 1.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_NEUTRAL, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BRAKE, obtained_sm.state);
}

void test_state_neutral_to_state_idle(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_NEUTRAL, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 0.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, obtained_sm.state);
}

void test_state_neutral_to_state_backward_drive(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_NEUTRAL, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_R,
                       .rpm = MIN_RPM,
                       .vel = MAX_VEL_TO_GEAR_R,
                       .gas = 2.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_BACKWARD_DRIVE, obtained_sm.state);
}

void test_state_neutral_to_state_forward_drive(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_NEUTRAL, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_1,
                       .rpm = MIN_RPM,
                       .vel = 5.0f,
                       .gas = 2.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_FORWARD_DRIVE, obtained_sm.state);
}

void test_state_neutral_update_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 5.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_RIGHT};

  set_state_machine(&curr_sm, STATE_NEUTRAL, current_ctx);

  curr_sm = get_state_machine();

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 2.0f,
                       .gas = 2.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  run_state_handler(&curr_sm, desired_ctx);

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_NEUTRAL, obtained_sm.state);
}

void test_state_neutral_fix_current_ctx(void) {
  StateMachine_t curr_sm = get_state_machine();

  Ctx_t current_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_2,
                       .rpm = MIN_RPM * -1,
                       .vel = -1.0f,
                       .gas = -30.0f,
                       .brake = 1.0f,
                       .blinker = BLINKER_OFF};

  set_state_machine(&curr_sm, STATE_NEUTRAL, current_ctx);

  curr_sm = get_state_machine();

  run_state_handler(&curr_sm, current_ctx);

  Ctx_t desired_ctx = {.start_button = BUTTON_ON,
                       .gear = GEAR_N,
                       .rpm = MIN_RPM,
                       .vel = 1.0f,
                       .gas = 0.0f,
                       .brake = 0.0f,
                       .blinker = BLINKER_OFF};

  StateMachine_t obtained_sm = get_state_machine();

  TEST_ASSERT_EQUAL_INT(BUTTON_ON, obtained_sm.ctx.start_button);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.brake, obtained_sm.ctx.brake);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.gas, obtained_sm.ctx.gas);
  TEST_ASSERT_EQUAL_FLOAT(desired_ctx.vel, obtained_sm.ctx.vel);
  TEST_ASSERT_EQUAL_UINT(desired_ctx.rpm, obtained_sm.ctx.rpm);
  TEST_ASSERT_EQUAL_INT(desired_ctx.gear, obtained_sm.ctx.gear);
  TEST_ASSERT_EQUAL_INT(desired_ctx.blinker, obtained_sm.ctx.blinker);
  TEST_ASSERT_EQUAL_INT(STATE_NEUTRAL, obtained_sm.state);
}