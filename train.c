#define _POSIX_C_SOURCE 199309L
#include "dataset_loader.h"
#include "matrix.h"
#include "neural_network.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define EPOCH 5
float train(int run, float (*activation)(float), float (*derivative_activation)(float), unsigned int seed, bool use_BCE, float learning_rate)
{
    struct matrix *img_data = load_images(PATH_TRAIN_IMAGES, TOTAL_IMAGES, TOTAL_IMAGES_PIXELS);
    struct matrix *labels = load_labels(PATH_TRAIN_LABELS, TOTAL_IMAGES);
    struct matrix *test_images = load_images(PATH_TEST_IMAGES, TOTAL_TEST_IMAGES, TOTAL_TEST_PIXELS);
    struct matrix *test_answers = load_labels(PATH_TEST_LABELS, TOTAL_TEST_IMAGES);
    float success_rate = 0;
    double secs = 0;
    for (int r = 0; r < run; r++){
        srand(seed + r);
        struct matrix res;
        res.column = 784;
        res.row = 1;
        layer *layer1 = nn_layer_dense_init(784, 10);
        // struct matrix* output = nn_forward_press(img_data, layer1, activation_leaky_ReLu); // output is for future layers
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);
        for (int e = 0; e < EPOCH; e++){
            for (int i = 0; i < 60000; i++){
                res.data = img_data->data + (i * 784);
                nn_forward_pass(&res, layer1, activation);
                nn_backprop(&res, layer1, derivative_activation, (int)labels->data[i], use_BCE, learning_rate);
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &end);
        secs += (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
        int correct = 0;
        for (int i = 0; i < 10000; i++){
            res.data = test_images->data + (i * 784);
            struct matrix *curr = nn_forward_pass(&res, layer1, activation);
            if (matrix_output_argmax(curr) == test_answers->data[i]){
                correct++;
            }
        }
        success_rate += (correct * 100.0) / 10000;
        free(layer1);
    }
    secs/=run;
    printf("avg train time per run: %.2fs\n", secs / run);
    return (success_rate / run);
}