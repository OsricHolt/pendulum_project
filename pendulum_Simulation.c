#include <stdint.h>
#include <stdio.h>
#include <math.h>

void derivs(float * state, float * slope);
void rk4(float * state, float * slope);

const float length = 1; // meters
const float g = 9.81; // m/s^2
float t = 0;
float dt = 0.02; // seconds



int main (){

    float state[2];
    float slope[2];
    float startingAngle;


    printf("Starting angle: (degrees)");
    scanf("%f", &startingAngle);
    printf(" Your angle is %f\n", startingAngle);
    startingAngle = startingAngle * (M_PI / 180); // convert to radians
    state[0] = startingAngle;
    state[1] = 0;
    while (t < 5){
        printf("time: %f, theta: %f, theta_dot: %f\n", t, state[0], state[1]);
        rk4(state, slope);
        state[0] = state[0] + slope[0] * dt;
        state[1] = state[1] + slope[1] * dt;
        t = t + dt;
    }

}

void derivs(float * state, float * slope){ // calculates the derivatives of the state variables
    slope[1] = (-g/length) * sin(state[0]); // calculates the second derivative of theta
    slope[0] = state[1]; // calculates the first derivative of theta
}

void rk4(float * state, float * slope){
    float k1[2], k2[2], k3[2], k4[2], newState[2];
    derivs(state, k1);
    newState[0] = state[0] + 0.5 * k1[0] * dt;
    newState[1] = state[1] + 0.5 * k1[1] * dt;
    derivs(newState, k2);
    newState[0] = state[0] + 0.5 * k2[0] * dt;
    newState[1] = state[1] + 0.5 * k2[1] * dt;
    derivs(newState, k3);
    newState[0] = state[0] + k3[0] * dt;
    newState[1] = state[1] + k3[1] * dt;
    derivs(newState, k4);
    slope[0] = (k1[0] + 2*k2[0] + 2*k3[0] + k4[0]) /6;
    slope[1] = (k1[1] + 2*k2[1] + 2*k3[1] + k4[1]) /6;
}