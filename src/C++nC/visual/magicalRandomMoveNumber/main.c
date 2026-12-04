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
      printf("%2d", state[j][i]);
      }
    }
    printf("\n");
  }
}

void init(void){
  state[10][10] = 90;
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
      if (state[j][i]) {
        const int *move = moves[rand() % 8];
        int nj = j + move[0];
        int ni = i + move[1];
        if (nj >= 0 && nj < HEIGHT && ni >= 0 && ni < WIDTH) {
          next[j][i]--;
          next[nj][ni]++;
        }
      }
    }
}
  memcpy(state, next, sizeof(int) * WIDTH * HEIGHT);
}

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
  usleep(300000);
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
