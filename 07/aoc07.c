#include <stdio.h>
#include <string.h>
#include <math.h>

typedef struct Rules {
  char name[32];
  int type;
  int x;
  int y;
  char ref1[32];
  char ref2[32];
  //part 2 
  int id;
  int r1;
  int r2;
} Rule;

Rule rules[5000];
int nr = 0;

char names[2000][32];
int nn = 0;
int kn[2000], qx[2000], qy[2000];

int known[5000];
int px[5000];
int py[5000];

int find(char* name) {
  for(int i = 0; i < nr; i++) {
    if(strcmp(rules[i].name, name) == 0) {
      return i;
    }
  }
  return -1; 
}

int get_id(char* name) {
  for(int i = 0; i < nn; i++) {
    if(strcmp(names[i], name) == 0) {
      return i;
    }
  }
  strcpy(names[nn], name);
  return nn++;
}

void resolve(int i) {
  if(known[i]) {
    return; 
  }
  if(rules[i].type == 0) {
    px[i] = rules[i].x;
    py[i] = rules[i].y;
    
  }
  else if(rules[i].type == 1) {
    int j = find(rules[i].ref1);
    resolve(j);
    px[i] = px[j] + rules[i].x;
    py[i] = py[j] + rules[i].y;
  }
  else if(rules[i].type == 2) {
    int a = find(rules[i].ref1);
    resolve(a);
    int b = find(rules[i].ref2);
    resolve(b);
    px[i] = (px[a] + px[b]) / 2;
    py[i] = (py[a] + py[b]) / 2;
     
  }
  known[i] = 1;
  
}

int main() {
  char line[100];


  FILE* file = fopen("input.txt", "r");
  if(file == NULL) {
    perror("fopen");
    return 1;
  }

  while(fgets(line, sizeof line, file)){

    if(sscanf(line, "%s is at %d,%d", rules[nr].name, &rules[nr].x, &rules[nr].y) == 3) {
      rules[nr].type = 0;
    } 
    else if(sscanf(line, "%s is %d,%d from %s", rules[nr].name, &rules[nr].x, &rules[nr].y, rules[nr].ref1) == 4) {
      rules[nr].type = 1;
    } 
    else {
      sscanf(line, "%s is between %s and %s", rules[nr].name, rules[nr].ref1, rules[nr].ref2);
      rules[nr].type = 2;
    }
    nr++;
  }

  fclose(file);
  
  int s = find("SHOVEL");
  resolve(s);

  printf("%d,%d\n", px[s], py[s]);

  //part 2 

  for (int i = 0; i < nr; i++) {
    rules[i].id = get_id(rules[i].name);
    if (rules[i].type >= 1) rules[i].r1 = get_id(rules[i].ref1);
    if (rules[i].type == 2) rules[i].r2 = get_id(rules[i].ref2);
  }

  static double M[800][900];
  int pivrow[900];

  int W = nn + 2;
  for (int i = 0; i < nr; i++) {
      Rule *r = &rules[i];
      if (r->type == 0) {
          M[i][r->id] = 1;  M[i][nn] = r->x;  M[i][nn+1] = r->y;
      } else if (r->type == 1) {
          M[i][r->id] += 1; M[i][r->r1] -= 1; M[i][nn] = r->x; M[i][nn+1] = r->y;
      } else {
          M[i][r->id] += 2; M[i][r->r1] -= 1; M[i][r->r2] -= 1;
      }
  }

  int row = 0;
  for (int c = 0; c < nn; c++) {
      pivrow[c] = -1;
      int best = row;
      for (int k = row; k < nr; k++)
          if (fabs(M[k][c]) > fabs(M[best][c])) best = k;
      if (row >= nr || fabs(M[best][c]) < 1e-9) continue;

      for (int j = 0; j < W; j++) {
          double t = M[row][j]; M[row][j] = M[best][j]; M[best][j] = t;
      }
      double p = M[row][c];
      for (int j = 0; j < W; j++) M[row][j] /= p;

      for (int k = 0; k < nr; k++) {
          if (k == row || M[k][c] == 0) continue;
          double f = M[k][c];
          for (int j = 0; j < W; j++) M[k][j] -= f * M[row][j];
      }
      pivrow[c] = row++;
  }

  int t = get_id("X");
  int pr = pivrow[t];
  printf("%ld,%ld\n", lround(M[pr][nn]), lround(M[pr][nn+1]));

  return 0;
}
