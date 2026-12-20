#include "dataset_loader.h"
#include <stdio.h>
#include <assert.h>
#include "matrix.h"

static void test_images_shape(void){
    load_train_images();
    struct matrix * m = load_train_images();
    assert(m->row == TOTAL_IMAGES);
    assert(m->column == SINGLE_IMAGE);
}
static void test_images_size(void){
    load_train_images();
    struct matrix * m = load_train_images();
    for (int i = 0; i < TOTAL_PIXELS; i++){
        assert(m->data[i] >= 0);
        assert(m->data[i] <= 1);
    }
}
static void test_labels_shape(void){
    load_train_labels();
    struct matrix * m = load_train_labels();
    assert(m->row == TOTAL_IMAGES);
    assert(m->column == 1);
    assert(m->data[0] == 5);
}
static void test_labels_size(void){
    load_train_labels();
    struct matrix * m = load_train_labels();
    for (int i = 0; i < TOTAL_IMAGES; i++){
        assert(m->data[i] >= 0);
        assert(m->data[i] <= 9);
    }
}

int main() {
    test_images_shape();
    test_images_size();
    test_labels_shape();
    test_labels_size();
    printf("all test pass");
}