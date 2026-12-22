#include "dataset_loader.h"
#include "matrix.h"
#include "neural_network.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(NULL));
  struct matrix *labels = load_train_labels;
  struct matrix res;
  res.column = 1;
  res.row = 784;
  struct matrix *img_data = load_train_images();
  layer *layer1 = nn_layer_dense_init(784, 10);
  struct matrix* output = nn_forward_press(img_data, layer1, activation_leaky_ReLu); // output is for future layers
  for (int i = 0; i < 60000; i++){
    res.data = img_data->data + (i*784);
    nn_backprop(&res,layer1,derivative_leaky_ReLu,(int)labels->data[i]);
  }

  


  // Calculate the total error compared to the target '5'
  float total_error = matrix_errorfunction(layer1->output, 5);

  printf("Total Network Error for target 5: %f\n", total_error);
}