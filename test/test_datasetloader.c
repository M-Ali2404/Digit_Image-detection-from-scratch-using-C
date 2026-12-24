#include "../dataset_loader.h"
#include "../matrix.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void test_images_shape(void) {
  struct matrix *m = load_images(PATH_TRAIN_IMAGES, TOTAL_IMAGES, TOTAL_IMAGES_PIXELS);
  assert(m->row == TOTAL_IMAGES);
  assert(m->column == SINGLE_IMAGE);
  free(m->data);
  free(m);
}

static void test_images_pixel_range(void) {
  struct matrix *m = load_images(PATH_TRAIN_IMAGES, TOTAL_IMAGES, TOTAL_IMAGES_PIXELS);
  for (int i = 0; i < TOTAL_IMAGES_PIXELS; i++) {
    assert(m->data[i] >= 0);
    assert(m->data[i] <= 1);
  }
  free(m->data);
  free(m);
}

static void test_labels_shape(void) {
  struct matrix *m = load_labels(PATH_TRAIN_LABELS, TOTAL_IMAGES);
  assert(m->row == TOTAL_IMAGES);
  assert(m->column == 1);
  assert(m->data[0] == 5);
  free(m->data);
  free(m);
}

static void test_labels_range(void) {
  struct matrix *m = load_labels(PATH_TRAIN_LABELS, TOTAL_IMAGES);
  for (int i = 0; i < TOTAL_IMAGES; i++) {
    assert(m->data[i] >= 0);
    assert(m->data[i] <= 9);
  }
  free(m->data);
  free(m);
}

int main() {
  test_images_pixel_range();
  test_images_shape();
  test_labels_range();
  test_labels_shape();
  printf("all test pass");
}