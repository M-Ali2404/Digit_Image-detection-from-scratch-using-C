#define TOTAL_IMAGES 60000
#define TOTAL_PIXELS (784 * 60000)
#define SINGLE_IMAGE (784)
struct matrix *load_train_images();
struct matrix *load_train_labels();
