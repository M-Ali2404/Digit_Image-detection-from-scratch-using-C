#include "matrix.h"
#include "neural_network.h"
#include <stdlib.h>
#include <stdio.h>
#include "datasetloader.h"
#include <time.h>

int main() {
    srand(time(NULL));
    struct matrix *img_data;
    img_data = training();
    layer* input =nn_layer_dense_init(784,10);
    nn_forward_press(img_data, input, activation_leaky_ReLu);

// Calculate the total error compared to the target '5'
    float total_error = matrix_errorfunction(input->output, 5);

    printf("Total Network Error for target 5: %f\n", total_error);
}