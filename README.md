# Browser Simulat în C

Acest proiect simulează un browser simplificat care gestionează tab-uri, pagini și istoricul de navigare. Operațiile sunt citite din fișierul de intrare "tema1.in" și afișate în fișierul de ieșire "tema1.out"

## Structuri de Date

- **page**: reprezintă o pagină web (id, url, descriere).
- **stack (TStack)**: stivă folosită pentru istoric (backward / forward).
- **tab**: reprezintă un tab de browser.
- **tabsList**: listă dublu înlănțuită circulară cu santinelă de tab-uri.
- **browser**: conține tab-ul curent și lista de tab-uri.

---

## Funcții Auxiliare Implementate

### `page default_page()`
Inițializează pagina implicită (`https://acs.pub.ro/`) cu descrierea `"Computer Science"` (șir de caractere alocat dinamic) și id-ul 0.

### `TStack init_stack()`
Inițializează o stivă goală, alocând dinamic o celulă fără informație (`backwardStack` sau `forwardStack`).

### `void free_stack(TStack *st)`
Eliberează toată memoria asociată unei stive.

### `tab *init_tab(page *p)`
Alocă dinamic o structură de tip tab* care are ca pagină curentă `p[0]` (pagina implicită). Inițializează stivele `backward` și `forward`.

### `void free_tab(tab **t)`
Eliberează memoria unui tab (inclusiv stivele).

### `tabsList initL(page *p)`
Inițializează lista circulară dublu înlănțuită de tab-uri (alocă dinamic santinela și elementul cu tab-ul inițial).

### `browser init_browser(page *p)`
Creează structura de browser, inițializează lista de tab-uri și setează tab-ul curent ca fiind primul tab.

### `page *read_pages(FILE *in, int *max_pages)`
Citește paginile din fișierul de input și le salvează într-un vector de pagini alocat dinamic. Prima pagină este cea implicită.

---

## Operații Browser

### `void PRINT(browser *br, FILE *out)`
Afișează ID-urile tab-urilor în ordine circulară, începând cu cel curent, și descrierea paginii curente.

### `void NEW_TAB(browser *br, int *last_id, page *p)`
Alocă dinamic un nou element de tip tabsList, îl inițializează cu pagina default, îl adaugă în listă, îi setează id-ul cu (id-ul ultimului tab creat) + 1 și îl setează ca tab curent.

### `void CLOSE(browser *br, FILE *out)`
Închide tab-ul curent, doar dacă nu este tab-ul inițial (`id != 0`). Altfel, afișează `403 Forbidden`. Tab-ul este eliminat din listă, iar memoria aferentă lui este dezalocată.

### `void OPEN(browser *br, int id, FILE *out)`
Se caută în lista tab-ul cu id-ul specificat și se setează ca tab curent. Dacă ID-ul nu există, afișează `403 Forbidden`.

### `void NEXT(browser *br)` și `void PREV(browser *br)`
Navighează la următorul / precedentul tab din listă (circular).

### `void PAGE(browser *br, int id, page *p, FILE *out, int *max_pages)`
Caută în vectorul de pagini pagina cu id-ul specificat. Dacă pagina există, se alocă un element nou în stiva backward care ia valoarea paginii curente, iar pagina curentă devine cea găsită ulterior. Stiva forward este golită (se eliberează memoria). Dacă ID-ul nu există, afișează `403 Forbidden`.

### `void PRINT_HISTORY(browser *br, int id, FILE *out)`
Caută în lista de tab-uri tab-ul cu id-ul specificat. Dacă acesta este găsit se afișează istoricul aferent tab-ului. Sunt afișate mai întâi paginile din stiva forward, bottom to top, pagina curentă și apoi paginile din stiva backward top to bottom. Dacă ID-ul nu există, afișează `403 Forbidden`.

### `void BACKWARD(browser *br, FILE *out)`
Mai întâi verifică dacă există pagini în stiva backward. În caz afirmativ, se alocă un nou element în stiva forward care ia valoarea fostei pagini curente. Pagina curentă ia valoarea paginii ultimului element din stiva backward, care este șters din stivă (și dezalocat). În caz contrar, afișează `403 Forbidden`.

### `void FORWARD(browser *br, FILE *out)`
Mai întâi verifică dacă există pagini în stiva forward. În caz afirmativ, se alocă un nou element în stiva backward care ia valoarea fostei pagini curente. Pagina curentă ia valoarea paginii ultimului element din stiva forward, care este șters din stivă (și dezalocat). În caz contrar, afișează `403 Forbidden`.

---

## Funcții de Utilitate

### `void operations(...)`
Citește și execută toate comenzile (operațiile) din fișierul de input, în ordine.

### `void free_browser(browser *br)`
Eliberează toată memoria asociată browserului și tab-urilor sale.

### `void free_pages(page **p, int *max_pages)`
Eliberează memoria alocată paginilor (inclusiv descrierile).

---

## Punctaj obținut pe checker local:
Total: 100/100  
Valgrind: 20/20
