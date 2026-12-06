#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int nbr[4000][4];
static int deg[4000];

void add_edge(int a, int b) {
  for(int i = 0; i < deg[a]; i++) {
    if(nbr[a][i] == b) {
      return;
    }
  } 
  nbr[a][deg[a]++] = b;
  nbr[b][deg[b]++] = a;
}

void bfs(int start, int *dist) {
  memset(dist, -1, 4000* sizeof(int));
  dist[start] = 0;
  static int queue[4000];
  int head = 0;
  int tail = 0;
  queue[tail++] = start;

  while(head < tail) {
    int v = queue[head];
    head++;
    for (int k = 0; k < deg[v]; k++) {
      int w = nbr[v][k];
      if(dist[w] == -1) {
        dist[w] = dist[v] + 1;
        queue[tail++] = w; 
      }
    }
  }
}

int M[8][4] = {
  { 1, 0, 0, 1}, { 1, 0, 0,-1}, {-1, 0, 0, 1}, {-1, 0, 0,-1},
  { 0, 1, 1, 0}, { 0, 1,-1, 0}, { 0,-1, 1, 0}, { 0,-1,-1, 0},
};

int main() {

  int corners[4];
  int N = 0;
  int n = 1; 
  int nc = 0;
  char line[256];
  static int dist[4][4000];
  static int row[4000];
  static int col[4000];
  int b = 0;

  FILE* file = fopen("input.txt", "r");
  if(file == NULL) {
    perror("fopen");
    return 1;
  }

  while(fgets(line, sizeof line, file)) {
    char *p;
    int a = strtol(line, &p, 10);
    do {
      p++;
      int b = strtol(p, &p, 10);
      add_edge(a,b);
    } while (*p == ',');
  
  }

  fclose(file);

  for(int i = 0; i < 4000; i++) {
    if(deg[i] > 0) {
      N++;
      if(deg[i] == 2) {
        corners[nc ++] = i;
      }
    }
  }

  while (n * n < N) n++;
  
  for(int i = 0; i < 4; i++) {
    bfs(corners[i], dist[i]);
  }
  
  for(int id = 0; id < 4000; id++) {
    if(deg[id] > 0 && dist[0][id] == n-1 
      && dist[1][id] == n-1
      && dist[2][id] == n-1
      && dist[3][id] == n-1) {
      printf("%d\n", id);
    }
  }
  
  //part 2
  int target = 2026;
  
  for(int i = 0; i < 4; i++) {
    if(dist[0][corners[i]] == n-1) {
      b = i;
      break;
    }
  }

  for (int id = 0; id < 4000; id++) {
    if(deg[id] > 0) {
      int dA = dist[0][id];
      int dB = dist[b][id];
      col[id] = (dA - dB + n-1) /2;
      row[id] = (dA - col[id]);
    }
  }

  int X[4] = {0, 47, 29, 56};
  int Y[4] = {0, 30, 59, 35};
  int best = -1;

  for(int m = 0; m < 8; m++) {
    int ok = 1;
    for(int k = 2; k <= 3; k++) {
      int dr = row[k] - row[1];
      int dc = col[k] - col[1];
      int dx = M[m][0]*dr + M[m][1]*dc;
      int dy = M[m][2]*dr + M[m][3]*dc;
      if(dx != X[k] - X[1] || dy != Y[k] - Y[1]) ok = 0;
    }
    if(ok) {
      best = m;
      break;
    }
  }
  int dr = row[target] - row[1];
  int dc = col[target] - col[1];
  int dx = M[best][0]*dr + M[best][1]*dc;
  int dy = M[best][2]*dr + M[best][3]*dc;

  printf("%d,%d\n", X[1] +dx, Y[1] + dy);

  return 0;
}
