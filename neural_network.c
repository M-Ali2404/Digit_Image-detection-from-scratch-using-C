#include "matrix.h"
#include "neural_network.h"
#include <stdlib.h>
#include <stdio.h>
#include "datasetloader.h"

struct matrix* nn_forward_press(struct matrix *input, layer *l,float (*func)(float)){ // 
   dense* d = (dense*)l->param; 
   matrix_dot(input,d->weights,l->output);
   matrix_add(l->output,d->bias);
   matrix_apply(l->output,func);  // allows us to pick which activation function we want
   return l->output;
}

layer* nn_layer_dense_init(int input, int output) { // 
    layer *l = malloc(sizeof(layer)); //
    dense *p = malloc(sizeof(dense)); //
    p->weights  = matrix_new(input,output); //
    p->bias = matrix_new(1,output); //
    matrix_randomise(p->weights);
    matrix_randomise(p->bias);
    l-> param = p; //
    l->inputsize = input;
    l->outputsize = output;
    l->output = matrix_new(1, output); //
    return l;
}
float loss_square(float x){
    float output = x * x;
        return output;
}
// float cost_binary_cross_entropy(){
//     return;
// }
// float activation_error_functions(float guess, float target){
//     float diff = (target - guess)*(target - guess);
//     return diff;
// }
float activation_ReLu(float x){
    if (x < 0) {
        x = 0.0;
    } 
    return x;
}
float activation_leaky_ReLu(float x) {
    if (x < 0) {
        return 0.01 * x; 
    }
    return x;
}
float activation_sigmoid(float x){
    float output = 1/(1 + exp(x*-1));
    return output;
}
float matrix_errorfunction(struct matrix*m, int target){ // (output-expected)^2 later divided by all the n
    float mse = 0;
    for(int i = 0; i < m->total; i++) {
        float val = m->data[i];
        float expected;
        if(i == target) {
            expected = 1.0f; 
        } else {
            expected = 0.0f;
        }
        float error = val - expected;
        mse += (error * error);
    }
    // printf(mse / m->total);
    return mse / m->total;
}
float derivative_matrix_errorfunction(struct matrix*m, int target){ //
    float mse = 0;
    for(int i = 0; i < m->total; i++) {
        float val = m->data[i];
        float expected;
        if(i == target) {
            expected = 1.0f; 
        } else {
            expected = 0.0f;
        }
        float error = val - expected;
        mse += 2*error;
    }
    // printf("%.2f",mse / m->total);
    return mse / m->total;
}
float derivative_ReLu(float x){
    if (x > 0) {    
        return 1.0;
    } 
    return 0;
}
float derivative_leaky_ReLu(float x) {
    if (x > 0) {
        return 1.0; 
    }
    return 0.01;
}
float derivative_sigmoid(float x){
    // float output = 1/(1 + exp(x*-1));
    // return output;
    return x * (1.0f - x);
}
struct matrix* backpress(struct matrix *input, layer *l,float (*deriv_func)(float),int target) {
    dense* d = (dense*)l->param;
    float learning_rate = 0.01f;
    for (int i = 0;i<10;i++){
        float predicted_guess = l->output->data[i];
        float expected = 0.0f;
        if (i == target){
            expected = 1.0f;
        }
        float delta = (predicted_guess - expected) * deriv_func(predicted_guess);
        for (int j = 0; j < 784; j++) {
            int weight_idx = j * 10 + i; 
            float pixel_value = input->data[j];
            d->weights->data[weight_idx] -= learning_rate * delta * pixel_value;
        }
            d->bias->data[i] -= learning_rate * delta;
        }
}
void layer_print(layer* l) {
    printf("Layer (In: %d, Out: %d)\n", l->inputsize, l->outputsize);
    printf("Output Matrix:\n");
    matrix_print(l->output); // Reuse your matrix tool!
}
float matrix_output_argmax(struct matrix*m){
    float candidate = -1.0f;
    int winner = 0;
    for(int i = 0;i<m->total;i++){
        if (m->data[i]>candidate){
            candidate = m->data[i];
            winner = i;
        }
    }
    return winner;
}

// void error_signal{
//     // 2 instances if its a hidden layer or if its not 

// }


/*
        Notes for next time: Work on Backprop. I have the derivatives already i
                             just have backpress which should be similar to forward pressing

        notes: ok we have the derivatives right, we want to implement gradient 
        descent however we dont know how much to increase

*/