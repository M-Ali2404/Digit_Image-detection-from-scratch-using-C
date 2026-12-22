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



struct matrix * load_train_images(){
    unsigned char *train = malloc(sizeof(char)*TOTAL_PIXELS);
    FILE *trainInp = fopen("dataset/train-images.idx3-ubyte", "rb"); // opens the files and reads binary 
    if (trainInp == NULL){ // edge case in case nothing is there 
        printf("empty training input");
        free(train); // free used memory 
        return 0;
    }
    else{
        fseek(trainInp, 16, SEEK_SET); // skip the MNIST header
        fread(train,1,TOTAL_PIXELS, trainInp); // TOTAL PIXELS is the 60,000 x (28x28) image sizes, flattened so 60k x 784
        struct matrix *m = matrix_new(TOTAL_IMAGES,SINGLE_IMAGE); //single image is 784
        for (int i = 0; i<TOTAL_PIXELS; i++){
            m->data[i] = (float)train[i] / 255.0f; // normalising 
        }
        fclose(trainInp);
        free(train); // free used memory 
        return m; // Hand the matrix over to main
    }
}
struct matrix * load_train_labels(){
    unsigned char *train = malloc(sizeof(char)*TOTAL_IMAGES);
    FILE *trainInp = fopen("dataset/train-labels.idx1-ubyte", "rb");
    if (trainInp == NULL){
        printf("empty training input");
        free(train); // free used memory 
        return 0;
    }
    else{ 
        fseek(trainInp, 8, SEEK_SET); // skip the mnist header
        fread(train,1,TOTAL_IMAGES, trainInp);
        struct matrix *m = matrix_new(TOTAL_IMAGES,1); //60,000 images and 1 output the answer 
        for (int i = 0; i<TOTAL_IMAGES; i++){
            m->data[i] = (float)train[i];
        }
        fclose(trainInp);
        free(train);
        return m; // Hand the matrix over to main
    }
}


// current progress are able to read the pixel value from these images now we just need 
//to transform them intro a matrix, I did this earlier so it should be fine