#include <stdint.h>
#include <stdio.h>
#include <math.h>

void derivs(float * state);

const float length = 1; // meters
const float g = 9.81; // m/s^2
float t = 0;
float dt = 0.01; // seconds



int main (){

    float state[2];
    float startingAngle;


    printf("Starting angle: (degrees)");
    scanf("%f", &startingAngle);
    printf(" Your angle is %f\n", startingAngle);
    startingAngle = startingAngle * (M_PI / 180); // convert to radians
    state[0] = startingAngle;
    state[1] = 0;
    while (t < 2){
        derivs(state);
        printf("time: %f, theta: %f, theta_dot: %f\n", t, state[0], state[1]);
        t = t + dt;
    }

}

void derivs(float * state){
    float theta = state[0];
    float theta_dot_dot = (-g/length) * sin(theta);
    state[1] = state[1] + theta_dot_dot * dt;
    state[0] = theta + state[1] * dt;
}