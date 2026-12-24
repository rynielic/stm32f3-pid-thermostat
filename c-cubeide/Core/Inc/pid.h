#ifndef PID_H
#define PID_H

struct Pid {
	float kp;
	float ki;
	float kd;
	float setpoint;
	float previous_error;
	float integral;
};

struct Pid pid_new(float kp, float ki, float kd, float setpoint);

float pid_output(struct Pid *pid, float current_temperature, float dt);

#endif
