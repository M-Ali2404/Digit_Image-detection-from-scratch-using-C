#include "matrix.h"
#include "dataset_loader.h"
#include <stdlib.h>
#include <stdio.h>

// so my task is top load these data set we know its aw+b 
// we already have a matrix multiplier all we need is the a
// we have the training data set and its corresponding labels
// we have the grading set and its corresponding labels
// I will load the training set 

unsigned char buffer[784];



struct matrix * load_images(const char* filename,int total_images, int total_pixels){
    unsigned char *train = malloc(sizeof(char)*total_pixels);
    FILE *trainInp = fopen(filename, "rb"); // opens the files and reads binary 
    if (trainInp == NULL){ // edge case in case nothing is there 
        printf("empty training input");
        free(train); // free used memory 
        return 0;
    }
    else{
        fseek(trainInp, 16, SEEK_SET); // skip the MNIST header
        fread(train,1,total_pixels, trainInp); // TOTAL PIXELS is the 60,000 x (28x28) image sizes, flattened so 60k x 784
        struct matrix *m = matrix_new(total_images,SINGLE_IMAGE); //single image is 784
        for (int i = 0; i<total_pixels; i++){
            m->data[i] = (float)train[i] / 255.0f; // normalising 
        }
        fclose(trainInp);
        free(train); // free used memory 
        return m; // Hand the matrix over to main
    }
}
struct matrix * load_labels(const char* filename,int total_images){
    unsigned char *train = malloc(sizeof(char)*total_images);
    FILE *trainInp = fopen(filename, "rb");
    if (trainInp == NULL){
        printf("empty training input");
        free(train); // free used memory 
        return 0;
    }
    else{ 
        fseek(trainInp, 8, SEEK_SET); // skip the mnist header
        fread(train,1,total_images, trainInp);
        struct matrix *m = matrix_new(total_images,1); //60,000 images and 1 output the answer 
        for (int i = 0; i<total_images; i++){
            m->data[i] = (float)train[i];
        }
        fclose(trainInp);
        free(train);
        return m; // Hand the matrix over to main
    }
}
