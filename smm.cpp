#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#define MAX_N  4096
#define BLK_SIZE  128


double A[MAX_N][MAX_N];
double B[MAX_N][MAX_N];
double C[MAX_N][MAX_N];


//------- init ------------
void init_AB(int N){
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      A[i][j]=  (double)rand() / RAND_MAX;
      B[i][j]=  (double)rand() / RAND_MAX;
      C[i][j]=  0; 
    }
  }
}

void init_C(int N){
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j]=  0; 
    }
  }
}


//----- time now in milliseconds ----
double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1.0e6;
}


//----- GIVEN: matrix addition  ----
void matrix_add(int N) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j]=  A[i][j]+B[i][j]; 
    }
  }
}


//----- simple matrix multiplication  ----
void simple_matmul(int N) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      for (int k = 0; k < N; k++) {
        C[i][j] += A[i][k] * B[k][j];
      }
    }
  }
}

//----- blocked matrix multiplication  ----
void blocked_matmul(int N) {
  int S = BLK_SIZE;
  
  // Scratchpad buffers
  static double A_tile[BLK_SIZE][BLK_SIZE];
  static double B_tile[BLK_SIZE][BLK_SIZE];
  static double C_tile[BLK_SIZE][BLK_SIZE];

  for (int i = 0; i < N; i += S) {
    for (int j = 0; j < N; j += S) {
      // Load C_tile from DRAM
      for (int ii = 0; ii < S; ii++) {
        for (int jj = 0; jj < S; jj++) {
          C_tile[ii][jj] = C[i + ii][j + jj];
        }
      }
      
      for (int k = 0; k < N; k += S) {
        // Load A_tile from DRAM
        for (int ii = 0; ii < S; ii++) {
          for (int kk = 0; kk < S; kk++) {
            A_tile[ii][kk] = A[i + ii][k + kk];
          }
        }
        
        // Load B_tile from DRAM
        for (int kk = 0; kk < S; kk++) {
          for (int jj = 0; jj < S; jj++) {
            B_tile[kk][jj] = B[k + kk][j + jj];
          }
        }
        
        // Multiply-accumulate tiles
        for (int ii = 0; ii < S; ii++) {
          for (int kk = 0; kk < S; kk++) {
            for (int jj = 0; jj < S; jj++) {
              C_tile[ii][jj] += A_tile[ii][kk] * B_tile[kk][jj];
            }
          }
        }
      }
      
      // Write C_tile back
      for (int ii = 0; ii < S; ii++) {
        for (int jj = 0; jj < S; jj++) {
          C[i + ii][j + jj] = C_tile[ii][jj];
        }
      }
    }
  }
}



//----- main function, for init, call, time  ----

int main(void){
  srand(42);

  int N = 256;
  init_AB(N);
  init_C(N);

  simple_matmul(N);
  
  return 0;
}
