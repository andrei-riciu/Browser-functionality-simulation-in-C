/*RICIU Andrei-Cristian 314CB*/
#include "browser.h"

//initializeaza pagina default
page default_page() {
  page p;
  p.id = 0;
  strcpy(p.url, "https://acs.pub.ro/");
  p.url[19] = 0;
  p.description = (char *)malloc(17 * sizeof(char));
  strcpy(p.description, "Computer Science");
  return p;
}
//initializeaza stiva alocand primul element null
TStack init_stack() {
  TStack ST = (TStack)malloc(sizeof(SCel));
  if (!ST)
    return NULL;
  ST->info = NULL;
  ST->next = NULL;
  return ST;
}
//dezaloca memoria unei stive
void free_stack(TStack *st) {
  TStack aux;
  while ((*st) != NULL) {
    aux = *st;
    (*st) = (*st)->next;
    aux->info = NULL;
    aux->next = NULL;
    free(aux);
  }
}
//initializeaza un tab cu pagina default 
tab *init_tab(page *p) {
  tab *t = malloc(sizeof(tab));
  if (!t)
    return NULL;
  t->currentPage = &p[0];
  t->id = 0;
  t->backwardStack = init_stack();
  t->forwardStack = init_stack();
  return t;
}
//dezaloca memoria unui tab
void free_tab(tab **t) {
  free_stack(&(*t)->backwardStack);
  free_stack(&(*t)->forwardStack);
  (*t)->currentPage = NULL;
  free(*t);
  *t = NULL;
}
//initializeaza lista cu tab-uri, santinela si tab-ul 0 cu pagina default
tabsList initL(page *p) {
  tabsList TL, aux;
  TL = (tabsList)malloc(sizeof(TCel));
  if (!TL)
    return NULL;
  aux = (tabsList)malloc(sizeof(TCel));
  if (!aux)
    return NULL;
  TL->next = aux;
  TL->prev = aux;
  TL->info = NULL;
  aux->next = TL;
  aux->prev = TL;
  aux->info = init_tab(p);
  return TL;
}
//initializeaza structura browser
browser init_browser(page *p) {
  browser br;
  br.list = initL(p);
  br.current = br.list->next->info;
  return br;
}
//citeste din fisier informatiile despre pagini si le salveaza in vectorul de pagini alocat dinamic
page *read_pages(FILE *in, int *max_pages) {
  int n;
  page *p;
  fscanf(in, "%d\n", &n);
  *max_pages = n;
  p = (page *)malloc((n + 1) * sizeof(page));
  p[0] = default_page();
  for (int i = 1; i <= n; i++)
    p[i].id = 0;
  for (int i = 1; i <= n; i++) {
    fscanf(in, "%d\n", &p[i].id);
    fscanf(in, "%s\n", p[i].url);
    char s[256];
    fgets(s, 255, in);
    s[strlen(s) - 1] = 0;
    p[i].description = (char *)malloc((strlen(s) + 1) * sizeof(char));
    strcpy(p[i].description, s);
  }
  return p;
}
//afiseaza tab-urile(id) din tabslist in ordine circulara incepand cu tab-ul curent si pe urmatorul rand
//descrierea paginii curente din tab-ul curent
void PRINT(browser *br, FILE *out) {
  tabsList aux = br->list->next;
  while (aux->info != NULL && aux->info != br->current)
    aux = aux->next;
  tabsList it = aux;
  fprintf(out, "%d", it->info->id);
  it = it->next;
  while (it != aux) {
    if (it->info)
      fprintf(out, " %d", it->info->id);
    it = it->next;
  }
  fprintf(out, "\n");
  fprintf(out, "%s\n", br->current->currentPage->description);
}
//aloca un nou element in tabslist, initializeaza pagina curenta cu defaultpage
void NEW_TAB(browser *br, int *last_id, page *p) {
  tabsList aux = (tabsList)malloc(sizeof(TCel));
  aux->info = init_tab(p);
  tabsList last = br->list->prev;
  aux->info->id = ++(*last_id);
  br->current = aux->info;
  aux->prev = last;
  aux->next = br->list;
  br->list->prev->next = aux;
  br->list->prev = aux;
}
//sterge tab-ul current daca id ul lui este diferit de 0 si dezaloca memoria respectiva
void CLOSE(browser *br, FILE *out) {
  if (br->current->id == 0)
    fprintf(out, "403 Forbidden\n");
  else {
    tab *aux_tab = br->current;
    tabsList it = br->list->next;
    while (it->info && it->info != br->current)
      it = it->next;
    br->current = it->prev->info;
    it->next->prev = it->prev;
    it->prev->next = it->next;
    it->next = NULL;
    it->prev = NULL;
    it->info = NULL;
    free_tab(&aux_tab);
    free(it);
  }
}
//deschide tab-ull cu id-ul specificat daca este gasit in tabslist
void OPEN(browser *br, int id, FILE *out) {
  tabsList aux = br->list->next;
  while (aux->info && aux->info->id != id) {
    aux = aux->next;
  }
  if (aux->info == NULL)
    fprintf(out, "403 Forbidden\n");
  else
    br->current = aux->info;
}
//se trece la urmatorul tab din tabslist
void NEXT(browser *br) {
  tabsList aux = br->list->next;
  while (aux->info && aux->info != br->current) {
    aux = aux->next;
  }
  if (aux->next->info)
    br->current = aux->next->info;
  else
    br->current = aux->next->next->info;
}
//se trece la tab-ul anterior
void PREV(browser *br) {
  tabsList aux = br->list->next;
  while (aux->info && aux->info != br->current) {
    aux = aux->next;
  }
  if (aux->prev->info)
    br->current = aux->prev->info;
  else
    br->current = aux->prev->prev->info;
}
//in tab-ul curent se deschide pagina cu id-ul dat daca aceasta exista in vectorul de pagini
//pagina curenta se adauga la stiva backward iar stiva forward se goleste
void PAGE(browser *br, int id, page *p, FILE *out, int *max_pages) {
  int i = 0;
  for (i = 0; i <= *max_pages && p[i].id != id; i++)
    ;
  if (i <= *max_pages) {
    if (br->current->backwardStack->info == NULL)
      br->current->backwardStack->info = br->current->currentPage;
    else {
      TStack aux = (TStack)malloc(sizeof(SCel));
      aux->info = br->current->currentPage;
      aux->next = NULL;
      TStack last = br->current->backwardStack;
      while (last->next)
        last = last->next;
      last->next = aux;
    }
    br->current->currentPage = &p[i];
    if (br->current->forwardStack->next)
      free_stack(&br->current->forwardStack->next);
    br->current->forwardStack->info = NULL;
    br->current->forwardStack->next = NULL;
  } else
    fprintf(out, "403 Forbidden\n");
}
//se afiseaza istoricul tab-ului cu id ul dat incepand cu forwardstack, pagina curenta si apoi backwardstack in ordine inversa
void PRINT_HISTORY(browser *br, int id, FILE *out) {
  tabsList it = br->list->next;
  while (it->info != 0x0 && it->info->id != id)
    it = it->next;
  if (it->info) {
    TStack aux = it->info->forwardStack;
    if (aux->info)
      while (aux) {
        fprintf(out, "%s\n", aux->info->url);
        aux = aux->next;
      }
    fprintf(out, "%s\n", it->info->currentPage->url);
    if (it->info->backwardStack->info) {
      TStack last = it->info->backwardStack;
      while (last->next != NULL)
        last = last->next;
      if (last->info)
        fprintf(out, "%s\n", last->info->url);
      aux = it->info->backwardStack;
      while (aux->next && aux->next != last) {
        TStack copy = aux;
        while (copy != last && copy->next != last)
          copy = copy->next;
        last = copy;
        fprintf(out, "%s\n", copy->info->url);
      }
      if (it->info->backwardStack != last)
        fprintf(out, "%s\n", it->info->backwardStack->info->url);
    }
  } else
    fprintf(out, "403 Forbidden\n");
}
//se navigheaza inapoi in pagini. pagina curenta trece in fstack iar in pagina curenta se deschide ultima pagina din bstack
void BACKWARD(browser *br, FILE *out) {
  if (!br->current->backwardStack->info)
    fprintf(out, "403 Forbidden\n");
  else {
    TStack last_back = br->current->backwardStack;
    while (last_back->next)
      last_back = last_back->next;
    TStack last_forward = br->current->forwardStack;
    while (last_forward->next)
      last_forward = last_forward->next;
    if (!br->current->forwardStack->info) {
      br->current->forwardStack->info = br->current->currentPage;
    } else {
      TStack aux = (TStack)malloc(sizeof(SCel));
      aux->info = br->current->currentPage;
      aux->next = NULL;
      last_forward->next = aux;
    }
    br->current->currentPage = last_back->info;
    if (br->current->backwardStack->next) {
      TStack before_last = br->current->backwardStack;
      while (before_last->next && before_last->next != last_back)
        before_last = before_last->next;
      before_last->next = NULL;
      free_stack(&last_back);
    } else {
      br->current->backwardStack->info = NULL;
    }
  }
}
//se navigheaza inainte in pagini. pagina curenta trece in bstack iar in pagina curenta se deschide ultima pagina din fstack
void FORWARD(browser *br, FILE *out) {
  if (!br->current->forwardStack->info)
    fprintf(out, "403 Forbidden\n");
  else {
    TStack last_back = br->current->backwardStack;
    while (last_back->next)
      last_back = last_back->next;
    TStack last_forward = br->current->forwardStack;
    while (last_forward->next)
      last_forward = last_forward->next;
    if (!br->current->backwardStack->info)
      br->current->backwardStack->info = br->current->currentPage;
    else {
      TStack aux = (TStack)malloc(sizeof(SCel));
      aux->info = br->current->currentPage;
      aux->next = NULL;
      last_back->next = aux;
    }
    br->current->currentPage = last_forward->info;
    if (br->current->forwardStack->next) {
      TStack before_last = br->current->forwardStack;
      while (before_last->next != last_forward)
        before_last = before_last->next;
      before_last->next = NULL;
      free_stack(&last_forward);
    } else {
      br->current->forwardStack->info = NULL;
    }
  }
}
//citeste operatiile din fisier si le executa pe rand
void operations(browser *br, page *p, FILE *in, FILE *out, int *last_id,
                int *max_pages) {
  int n;
  fscanf(in, "%d", &n);
  for (int i = 1; i <= n; i++) {
    char operation[20];
    fscanf(in, "%s", operation);
    if (strcmp(operation, "NEW_TAB") == 0)
      NEW_TAB(br, last_id, p);
    else if (strcmp(operation, "PRINT") == 0)
      PRINT(br, out);
    else if (strcmp(operation, "CLOSE") == 0)
      CLOSE(br, out);
    else if (strcmp(operation, "OPEN") == 0) {
      int id;
      fscanf(in, "%d\n", &id);
      OPEN(br, id, out);
    } else if (strcmp(operation, "NEXT") == 0)
      NEXT(br);
    else if (strcmp(operation, "PREV") == 0)
      PREV(br);
    else if (strcmp(operation, "PAGE") == 0) {
      int id;
      fscanf(in, "%d\n", &id);
      PAGE(br, id, p, out, max_pages);
    } else if (strcmp(operation, "PRINT_HISTORY") == 0) {
      int id;
      fscanf(in, "%d\n", &id);
      PRINT_HISTORY(br, id, out);
    } else if (strcmp(operation, "BACKWARD") == 0)
      BACKWARD(br, out);
    else if (strcmp(operation, "FORWARD") == 0)
      FORWARD(br, out);
  }
}
//dezaloca memoria alocata structurii de browser
void free_browser(browser *br) {
  br->current = NULL;
  br->list = br->list->next;
  while (br->list->info) {
    tabsList aux = br->list;
    br->list = br->list->next;
    free_tab(&aux->info);
    free(aux);
  }
  free(br->list);
}
//dezaloca memoria vectorului de pagini
void free_pages(page **p, int *max_pages) {
  for (int i = 0; i <= *max_pages; i++) {
    free(((*p) + i)->description);
  }
  free(*p);
}
