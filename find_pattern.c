#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

bool digitPatterns[10][7] = {
  {0, 0, 0, 0, 0, 0, 1},
  {1, 0, 0, 1, 1, 1, 1},
  {0, 0, 1, 0, 0, 1, 0},
  {0, 0, 0, 0, 1, 1, 0},
  {1, 0, 0, 1, 1, 0, 0},
  {0, 1, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 0, 0},
  {0, 0, 0, 1, 1, 1, 1},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 1, 0, 0}
};

int check_equal(bool patterns[10], int indicies[2]) {
    return (patterns[indicies[0]] == patterns[indicies[1]]);
}

// Add function declaration
int* count_up_helper(int *array, int index);

int* count_up(int *array){
    return count_up_helper(array, 0);
}

int* count_up_helper(int *array, int index){
    array[index]++;

    if (array[0] >= 7) {
        array[0] = 0;
        array[1] = 0; 
        return array;
    }

    if(index < 1){
        array[index + 1] = array[index] + 1;
    }

    if (array[index] >= 7){
        return count_up_helper(array, index-1 );
    }
    
    return array;
}

int main() {
    int indicies[2] = {0,1};

    for (int i = 0; i < 10; i++) {

        if (indicies[0] == indicies[1]) 
            break;
        
        if(!check_equal(digitPatterns[i], indicies)) {
            count_up(indicies);
            i = 0;
        }
       
    }

    printf("{%d, %d}\n", indicies[0], indicies[1]);
    return 0;
}