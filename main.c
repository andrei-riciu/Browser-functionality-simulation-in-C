/*RICIU Andrei-Cristian 314CB*/
#include "browser.h"

int main() {
  // se deschid fisierele de input/output
  FILE *in = fopen("tema1.in", "rt");
  FILE *out = fopen("tema1.out", "wt");
  // se aloca dinamic variabile si se citesc paginile
  page *p;
  int *last_id = (int *)calloc(1, sizeof(int));
  int *max_pages = (int *)malloc(sizeof(int));
  p = read_pages(in, max_pages);
  // se initializeaza browserul
  browser br;
  br = init_browser(p);
  // se citesc si se efectueaza operatii
  operations(&br, p, in, out, last_id, max_pages);
  // se elibereaza memoria si se inchid fisierele de input/output
  free(last_id);
  free_pages(&p, max_pages);
  free_browser(&br);
  free(max_pages);
  fclose(in);
  fclose(out);
  return 0;
}
