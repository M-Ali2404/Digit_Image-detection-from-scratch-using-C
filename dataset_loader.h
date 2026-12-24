
#define SINGLE_IMAGE 784
#define TOTAL_IMAGES 60000
#define TOTAL_IMAGES_PIXELS (784 * 60000)
#define TOTAL_TEST_PIXELS (784 * 10000)
#define TOTAL_TEST_IMAGES 10000
#define PATH_TRAIN_IMAGES "dataset/train-images.idx3-ubyte"
#define PATH_TRAIN_LABELS "dataset/train-labels.idx1-ubyte"
#define PATH_TEST_IMAGES  "dataset/t10k-images.idx3-ubyte"
#define PATH_TEST_LABELS  "dataset/t10k-labels.idx1-ubyte"
struct matrix *load_images(const char* filename,int total_images, int total_pixels);
struct matrix *load_labels(const char* filename,int total_images);
