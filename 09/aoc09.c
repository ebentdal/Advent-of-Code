#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define U 1
#define RT 2
#define D 4
#define LT 8

char shape_char[6] = {'|','-','F','7','L','J'};
int shape_dir[6] = {D|U,LT|RT,D|RT,D|LT,U|RT,U|LT};
int shape_cost[6] = {2, 3, 5, 7, 11, 13};

int dirs[4] = {U, RT, D, LT};
char grid[200][200];
int cand[200][200];
int v[200][200];
int h[200][200];
int R = 0;
int C = 0;

int set_edge(int r, int c, int dir, int val) {
  int *e;
  if(dir == U){
    if(r==0) return 0;
    e = &v[r-1][c];
  }
  if(dir == RT){
    if(c== C-1) return 0;
    e = &h[r][c];
  }
  if(dir == D){
    if(r==R-1) return 0;
    e = &v[r][c];
  }
  if(dir == LT){
    if(c==0) return 0;
    e = &h[r][c-1];
  }
  if(*e == val) return 0;
  *e = val;

  return 1;
}

int get_edge(int r, int c, int dir) {

  if(dir == U) {
    if(r==0) return 0;
    return v[r-1][c];
  }
  if(dir == RT) {
    if(c== C-1) return 0;
    return h[r][c];
  }
  if(dir == D) {
    if(r==R-1) return 0;
    return v[r][c];
  }
  if(dir == LT) {
    if(c==0) return 0;
    return h[r][c-1];
  }
  return 0;
}

int bits(int m) {
  int n = 0;
  while(m) {
    n += m & 1;
    m >>= 1;
  }
  return n;
}

int propagate(void) {
  int changed = 1;
  while(changed) {
    changed = 0;
    for(int r = 0; r < R; r++) {
      for(int c = 0; c < C; c++) {
        if(grid[r][c] != '.') continue;
        for(int i = 0; i < 6; i++) {
          if(!(cand[r][c] & (1 << i))) continue;
          for(int k = 0; k < 4; k++) {
            int e = get_edge(r, c, dirs[k]);
            int points = (shape_dir[i] & dirs[k]) != 0;
            if(e != -1 && e != points) cand[r][c] &= ~(1 << i);
          }
        }
        if(cand[r][c] == 0) return 0;
        for(int k = 0; k < 4; k++) {
          int all = 1, none = 1;
          for(int i = 0; i < 6; i++) {
            if(!(cand[r][c] & (1 << i))) continue;
            if(shape_dir[i] & dirs[k]) none = 0;
            else all = 0;
          }
          if(all) changed |= set_edge(r, c, dirs[k], 1);
          if(none) changed |= set_edge(r, c, dirs[k], 0);
        }
      }
    }
  }
  return 1;
}

int small_loop(void) {
  static int seen[200][200];
  memset(seen, 0, sizeof seen);

  int total = 0;
  for(int r = 0; r < R; r++)
    for(int c = 0; c < C; c++)
      if(grid[r][c] != '#') total++;

  for(int r = 0; r < R; r++) {
    for(int c = 0; c < C; c++) {
      if(grid[r][c] == '#' || seen[r][c]) continue;
      int cr = r, cc = c, from = 0, len = 0;
      while(1) {
        seen[cr][cc] = 1;
        int next = 0;
        for(int k = 0; k < 4; k++) {
          if(dirs[k] != from && get_edge(cr, cc, dirs[k]) == 1) {
            next = dirs[k];
            break;
          }
        }
        if(!next) break;
        if(next == U) cr--;
        else if(next == D) cr++;
        else if(next == RT) cc++;
        else cc--;
        len++;
        from = next < 4 ? next << 2 : next >> 2;
        if(cr == r && cc == c) {
          if(len < total) return 1;
          break;
        }
        if(seen[cr][cc]) break;
      }
    }
  }
  return 0;
}

int solve(void) {
  if(!propagate() || small_loop()) return 0;

  int br = -1, bc = -1, best = 7;
  for(int r = 0; r < R; r++) {
    for(int c = 0; c < C; c++) {
      if(grid[r][c] != '.') continue;
      int b = bits(cand[r][c]);
      if(b > 1 && b < best) { best = b; br = r; bc = c; }
    }
  }

  if(br < 0) return 1;

  void *bh = malloc(sizeof h), *bv = malloc(sizeof v), *bcand = malloc(sizeof cand);
  memcpy(bh, h, sizeof h);
  memcpy(bv, v, sizeof v);
  memcpy(bcand, cand, sizeof cand);

  int opts = cand[br][bc];
  for(int i = 0; i < 6; i++) {
    if(!(opts & (1 << i))) continue;
    cand[br][bc] = 1 << i;
    if(solve()) {
      free(bh); free(bv); free(bcand);
      return 1;
    }
    memcpy(h, bh, sizeof h);
    memcpy(v, bv, sizeof v);
    memcpy(cand, bcand, sizeof cand);
  }

  free(bh); free(bv); free(bcand);
  return 0;
}

long long score(){
  long long sum = 0;
  for(int r = 0; r < R; r++) {
    for(int c = 0; c < C; c++) {
      char ch = grid[r][c];
      int i = -1;

      if(ch == '#') continue;
      else if(ch == '.') {
        int m = cand[r][c];
        if(m == 0 || (m & (m - 1)) != 0) continue;
        i = 0;
        while(!(m & (1 << i))) i++;
      }
      else {
        i = 0;
        while(shape_char[i] != ch) i++;
      }

      sum += shape_cost[i] * (1 + r + 1000LL * c);
    }
  }
  return sum;

}

int main() {

  char line[256];

  FILE* file = fopen("input.txt","r");
  if(file == NULL) {
    perror("fopen");
    return 1;
  }

  while(fgets(line, sizeof line, file)){
    line[strcspn(line, "\r\n")] = '\0';
    if(line[0] == '\0') {
      continue;
    }
    strcpy(grid[R], line);
    R++;
  }
  fclose(file);
  C = strlen(grid[0]);

  memset(h, -1, sizeof h);
  memset(v, -1, sizeof v);

  for(int r = 0; r < R; r++) {
    for(int c = 0; c < C; c++) {
      char ch = grid[r][c];
      if(ch == '#') {
        for(int k = 0; k < 4; k++) {
          set_edge(r, c, dirs[k], 0);
        }
      }
      else if(ch == '.') {
        cand[r][c] = 63;
      }
      else {
        int i = 0;
        while(shape_char[i] != ch) i++;
        for(int k = 0; k < 4; k++) {
          if(shape_dir[i] & dirs[k]) set_edge(r, c, dirs[k], 1);
          else set_edge(r, c, dirs[k], 0);
        }
      }
    }
  }

  propagate();
  printf("%lld\n", score());

  //part 2
  
  solve();
  printf("%lld\n", score());

  return 0;
}
