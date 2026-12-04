#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30

int state [HEIGHT] [WIDTH] = {0};
int next [HEIGHT] [WIDTH] = {0};

void render(void){
  for (size_t j = 0; j < HEIGHT; j++) {
    for (size_t i = 0; i < WIDTH; i++) {
      if (!state[j][i]) {
        printf("%2c", ' ');
      }
      else {
        if (state[j][i] > 0) {
          printf("%2d", state[j][i]);
        } else {
          printf("%2c", 'F');
        }
      }
    }
    printf("\n");
  }
}

void init(void){
  state[10][10] = 90;
  
  // < 0 is a fool
  state[2][3] = -4;
  state[3][3] = -2;
  state[1][3] = -1;
  state[2][3] = -7;

  // for (size_t j = 0; j < HEIGHT; j++)
  //   for (size_t i = 0; i < WIDTH; i++)
  //       state[j][i] = rand() % 2;
  memcpy(next, state, sizeof(int) * WIDTH * HEIGHT);
}

const int moves[8][2]={
  {-1, -1}, {-1, 0}, {-1, 1},
  {0, -1},          {0, 1},
  {1, -1}, {1, 0},  {1, 1}
};

void update(void){
for (size_t j = 0; j < HEIGHT; j++) {
    for (size_t i = 0; i < WIDTH; i++) {
      if (state[j][i] > 0) {
        const int *move = moves[rand() % 8];
        int nj = j + move[0];
        int ni = i + move[1];

        if (nj >= 0 && nj < HEIGHT && ni >= 0 && ni < WIDTH) {
          if (state[nj][ni] < 0) {
            //if meet fool
            state[nj][ni]--;
            next[nj][ni]++;
          } else{
            next[j][i]--;
            next[nj][ni]++;
          }
        }
      }
    }
}
  memcpy(state, next, sizeof(int) * WIDTH * HEIGHT);
}

// from AI
// void update(void) {
//     for (size_t j = 0; j < HEIGHT; j++) {
//         for (size_t i = 0; i < WIDTH; i++) {
//             int neighbors = 0;
//             for (int k = 0; k < 8; k++) {
//                 int nj = (j) + moves[k][0];
//                 int ni = (i) + moves[k][1];
//                 if (nj >= 0 && nj < HEIGHT &&
//                     ni >= 0 && ni < WIDTH) {
//                     neighbors += (state[nj][ni] != 0);
//                 }
//             }
//             if (state[j][i]) {
//                 next[j][i] = (neighbors == 2 || neighbors == 3);
//             } else {
//                 next[j][i] = (neighbors == 3);
//             }
//         }
//     }
//   memcpy(state, next, sizeof(int) * WIDTH * HEIGHT);
// }

void clear_term(void){
  usleep(100000);
  system("clear");
}

int main(void){
  srand(time(NULL));
  init();

  while (1) {
    clear_term();
    render();
    update();
  }

  return 0;
}
