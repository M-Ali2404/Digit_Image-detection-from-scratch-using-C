Dev log to keep better track 

20/12/26 

Wanted to come back to this after a hiatus, semi working version left on school desktop but wanted to want to rebuild to get familiar 

goals -> reintegrate cuda and training loops,

I finished the loader and added some test, had to reread and understand what my code does, the test includes the 60k training images but not the 10k testing images (will get to that later!)

critique pointed out some errors like a not freeing on the edge case check, not updating a file with the updated header file names. Changing the backpress function to not include a return type.

I forgot the update the name of a define, this lead to me allocating much much more than needed. fixed

next goal -> training loop


22/12/26

Done training loops 
some bug fixes here and there and revisions 

next testing the training 

24/12/26

Ok cool, I adding to the dataset_loaders tests but it occurred to me that a lot this beginning to be duplicate code so now the test features less functions and more general functions where I fill in the parameters. So a bit of clean up.

then i added the evaluation loop. It runs the trained layer over the 10,000 test images, takes the argmax of each output, and compares that against the label to get the accuracy.

small bug I encountered was that the test_datasetloaders has its own main and also we have the main.c that cause some errors for now I made a test folder and will put each test there, the goal is to have the test run first then the program.

Now was running the engine (WHAT THIS ALL LEAD TOO !!!!) 

buttt there was an error my input was 784x1 and I needed a 1x784, thankfully I put an if condition, that checks mismatches so the flood of 60000 lines all in capitals screaming at me from the terminal "matrix mismatch in the matrix_dot function", made it pretty hard to miss the root of the problem, this is why checks are important. 
that being said I think one line was enough so I changed that check to exit rather than return, proper test to come later.

after that was fix first run came out at 88%

Made the epoch loop, minor bug: both used the variable i which never really ran it so now it uses e instead of i 

however I wanted to experiment but it quickly became VERY tedious. 

to solve this I stripped the main function and added the training to a different file called train.c and it has a function called training

at the start it took number of runs (so that I could average better), the activation function, the associated derivative to the activation function then a seed.
I added a BCE loss flag and learning rate as well to the parameters,
for the BCE loss flat, it works like this.. True when I want binary cross entropy else, False when I want mean squared error. I could turn that into function pointers but for now didnt need more than 2.

I then ran experiments here are the results 
```
without -O3 compiler flag

leaky ReLu, BCE:    89.11%      | avg train time per run: 2.65s # ReLU BCE rows use a shortcut that's only correct with sigmoid, so they aren't real BCE.
ReLu BCE:           90.38%      | avg train time per run: 2.58s # same problem here
sigmoid BCE:        91.06%      | avg train time per run: 2.54s
leaky ReLu, MSE:    91.03%      | avg train time per run: 2.52s
ReLu MSE:           89.09%      | avg train time per run: 2.59s
sigmoid MSE:        89.44%      | avg train time per run: 2.53s

with -O3 compiler flag

leaky ReLu, BCE:    89.11%      | avg train time per run: 0.66s # same problem here
ReLu BCE:           90.38%      | avg train time per run: 0.69s # same here
sigmoid BCE:        91.06%      | avg train time per run: 0.67s
leaky ReLu, MSE:    91.03%      | avg train time per run: 0.66s
ReLu MSE:           89.09%      | avg train time per run: 0.67s
sigmoid MSE:        89.44%      | avg train time per run: 0.71s
```

learning rate was 0.001 5 epochs and 5 runs 

I test more learning rates but I do not want just have a wall of tables as the focus is a devlog

0.1 blew the ReLUs up, and smaller worked much better. 

it was like 10% - 15% success rate with a 0.1 LR

my next goal is to add more testing and then to added hidden layers. Backprop is currently hardcoded for 784x10 and only updates one layer so it needs to work for any size and pass the error back to the the first layer.
