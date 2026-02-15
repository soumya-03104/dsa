# include <stdio.h>
int main()
{
    // DECLARE UNSORTED ARRAY
    int arr[10] = {47, 82, 15, 93, 28, 64, 71, 39, 56, 12};
    for(int i = 0; i < 10; i++){
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;

    }

    return 0;
}