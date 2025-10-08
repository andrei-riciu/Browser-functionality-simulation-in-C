/*RICIU Andrei-Cristian 314CB*/
#ifndef BROWSER_H
#define BROWSER_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//se definesc structurile de date cu care se lucreaza
typedef struct page {
  int id;
  char url[50];
  char *description;
} page;
typedef struct stack {
  page *info;
  struct stack *next;
} SCel, *TStack;
typedef struct tab {
  int id;
  struct page *currentPage;
  TStack backwardStack;
  TStack forwardStack;
} tab;
typedef struct tabsList {
  tab *info;
  struct tabsList *next, *prev;
} TCel, *tabsList;
typedef struct browser {
  struct tab *current;
  tabsList list;
} browser;

//se definesc antetele functiilor implementate in fisierul browser.c
page default_page();
tabsList initL(page *p);
TStack init_stack();
browser init_browser();
tab *init_tab(page *p);
void PRINT(browser *br, FILE *out);
void NEW_TAB(browser *br, int *last_id, page *p);
void CLOSE(browser *br, FILE *out);
void OPEN(browser *br, int id, FILE *out);
void PAGE(browser *br, int id, page *p, FILE *out, int *max_pages);
page *read_pages(FILE *in, int *max_pages);
void NEXT(browser *br);
void PREV(browser *br);
void operations(browser *br, page *p, FILE *in, FILE *out, int *last_id,
                int *max_pages);
void free_browser(browser *br);
void free_pages(page **p, int *max_pages);

#endif