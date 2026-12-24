#include "dataset_loader.h"
#include "matrix.h"
#include "neural_network.h"
#include "train.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define EPOCH 5 

int main() {
  printf("leaky ReLu, BCE:  %.2f\n",train(5,activation_leaky_ReLu,derivative_leaky_ReLu,42,true,0.001));
  printf("ReLu BCE: %.2f\n",train(5,activation_ReLu,derivative_ReLu,42,true,0.001));
  printf("sigmoid BCE: %.2f\n",train(5,activation_sigmoid,derivative_sigmoid,42,true,0.001));

  printf("leaky ReLu, MSE:  %.2f\n",train(5,activation_leaky_ReLu,derivative_leaky_ReLu,42,false,0.001));
  printf("ReLu MSE: %.2f\n",train(5,activation_ReLu,derivative_ReLu,42,false,0.001));
  printf("sigmoid MSE: %.2f\n",train(5,activation_sigmoid,derivative_sigmoid,42,false,0.001));
}