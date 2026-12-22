Dev log to keep better track 

20/12/26 

Wanted to come back to this after a hiatus, semi working version left on school desktop but wanted to want to rebuild to get familiar 

goals -> reintegrate cuda and training loops,

I finished the loader and added some test, had to reread and understand what my code does, the test includes the 60k training images but not the 10k testing images (will get to that later!)

critique pointed out some errors like a not freeing on the edge case check, not updating a file with the updated header file names. Changing the backpress function to not include a return type.

I forgot the update the name of a define, this lead to me allocating much much more than needed. fixed

next goal -> training loop


22/12/16

Done training loops 
some bug fixes here and there and revisions 

next testing the training 
