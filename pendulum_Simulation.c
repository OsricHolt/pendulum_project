#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

void derivs(float * state, float * slope);
void rk4(float * state, float * slope);
float randomFloat ();


const float length = 1; // meters
const float g = 9.81; // m/s^2
float t = 0;
float dt = 0.01; // seconds
float noiseAmplitude = 1;



int main (){

    srand((unsigned int)time(NULL) ^ (unsigned int)clock()); // XOR seconds with processor ticks

    float state[2]; // [theta, omega]
    float slope[2]; //
    float startingAngle;

    // Kalman filter variables
    float P[2][2]; // covariance matrix
    float Q[2][2]; // process noise
    float R;       // measurement noise (scalar since only measure theta)

    // Initialize covariance P
    P[0][0] = 1.0; 
    P[0][1] = 0.0;
    P[1][0] = 0.0; 
    P[1][1] = 1.0;

    // Process noise Q
    Q[0][0] = 0.001; 
    Q[0][1] = 0.0;
    Q[1][0] = 0.0;   
    Q[1][1] = 0.001;

    // Measurement noise R (theta only)
    R = 0.01;

    printf("Starting angle: (degrees)");
    scanf("%f", &startingAngle);
    printf(" Your angle is %f\n", startingAngle);
    startingAngle = startingAngle * (M_PI / 180); // convert to radians
    state[0] = startingAngle;
    state[1] = 0;
    float jacob[2][2];

    jacob[1][1] = 0
    jacob[1][2] = 1
    jacob[2][1] = (-g/length) * cos(state[0])
    jacob[2][2] = 0

    while (t < 5){
        printf("time: %f, theta: %f, theta_dot: %f\n", t, state[0], state[1]);
        rk4(state, slope);
        state[0] += slope[0] * dt;
        state[1] += slope[1] * dt;
        t = t + dt;
    }

    // We now create the simulated observation for the Kalman Filter

    float z;
    z = state[0] + randomFloat();
    printf("%f\n", z);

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

float randomFloat (){
float x = noiseAmplitude * ((float)rand() / RAND_MAX - 0.5f);
return x;
}

// float matrixMult(float * mat1, float * mat2){
//     int dim1 = sizeof(mat1) / sizeof(mat1[0]);
//     int dim2 = sizeof(mat2[0]) / sizeof(mat2[0][0]);
//     printf(dim1);
//     printf(dim2);
//     static float result[dim1][dim2];

// }