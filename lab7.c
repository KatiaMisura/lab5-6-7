#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>



typedef struct Cvor {
    int podatak;
    struct Cvor* sljedeci;
} Cvor;

typedef struct {
    Cvor* vrh;
    int brojElemenata;
    int kapacitet;
} Stog;


void inicijalizirajStog(Stog* s, int kapacitet) {
    s->vrh = NULL;
    s->brojElemenata = 0;
    s->kapacitet = kapacitet;
}


void push(Stog* s) {
    if (s->brojElemenata == s->kapacitet) {
        printf("Stog je pun!\n");
        return;
    }

    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;

    if (s->vrh == NULL) {
        novi->sljedeci = novi;
    }
    else {
        Cvor* zadnji = s->vrh;

        while (zadnji->sljedeci != s->vrh) {
            zadnji = zadnji->sljedeci;
        }

        novi->sljedeci = s->vrh;
        zadnji->sljedeci = novi;
    }

    s->vrh = novi;
    s->brojElemenata++;

    printf("Dodano na stog: %d\n", novi->podatak);
}


void pop(Stog* s) {
    if (s->vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* zaBrisanje = s->vrh;

    if (s->brojElemenata == 1) {
        s->vrh = NULL;
    }
    else {
        Cvor* zadnji = s->vrh;

        while (zadnji->sljedeci != s->vrh) {
            zadnji = zadnji->sljedeci;
        }

        s->vrh = s->vrh->sljedeci;
        zadnji->sljedeci = s->vrh;
    }

    printf("Uklonjen sa stoga: %d\n", zaBrisanje->podatak);

    free(zaBrisanje);
    s->brojElemenata--;
}


void ispisiStog(Stog* s) {
    if (s->vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* trenutni = s->vrh;

    printf("Stog (od vrha): ");

    do {
        printf("%d ", trenutni->podatak);
        trenutni = trenutni->sljedeci;
    } while (trenutni != s->vrh);

    printf("\n");
}


void obrisiStog(Stog* s) {
    while (s->brojElemenata > 0) {
        pop(s);
    }
}



typedef struct PrioritetniCvor {
    int podatak;
    int prioritet;
    struct PrioritetniCvor* sljedeci;
} PrioritetniCvor;

typedef struct {
    PrioritetniCvor* pocetak;
} Red;


void inicijalizirajRed(Red* r) {
    r->pocetak = NULL;
}


void enqueue(Red* r) {
    PrioritetniCvor* novi =
        (PrioritetniCvor*)malloc(sizeof(PrioritetniCvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->prioritet = rand() % 5 + 1;
    novi->sljedeci = NULL;

    
    if (r->pocetak == NULL ||
        novi->prioritet > r->pocetak->prioritet) {

        novi->sljedeci = r->pocetak;
        r->pocetak = novi;

    }
    else {
        PrioritetniCvor* trenutni = r->pocetak;

        
        while (trenutni->sljedeci != NULL &&
            trenutni->sljedeci->prioritet >= novi->prioritet) {

            trenutni = trenutni->sljedeci;
        }

        novi->sljedeci = trenutni->sljedeci;
        trenutni->sljedeci = novi;
    }

    printf("Dodano: %d | Prioritet: %d\n",
        novi->podatak, novi->prioritet);
}


void dequeue(Red* r) {
    if (r->pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    PrioritetniCvor* zaBrisanje = r->pocetak;

    printf("Uklonjeno: %d | Prioritet: %d\n",
        zaBrisanje->podatak,
        zaBrisanje->prioritet);

    r->pocetak = r->pocetak->sljedeci;

    free(zaBrisanje);
}


void ispisiRed(Red* r) {
    if (r->pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    PrioritetniCvor* trenutni = r->pocetak;

    printf("Red (od najveceg prioriteta):\n");

    while (trenutni != NULL) {
        printf("Podatak: %d | Prioritet: %d\n",
            trenutni->podatak,
            trenutni->prioritet);

        trenutni = trenutni->sljedeci;
    }
}


void obrisiRed(Red* r) {
    while (r->pocetak != NULL) {
        dequeue(r);
    }
}


int main() {
    srand(time(NULL));

    int kapacitet;
    int izbor, operacija;

    printf("Unesite maksimalan broj elemenata stoga: ");
    scanf("%d", &kapacitet);

    if (kapacitet <= 0) {
        printf("Kapacitet mora biti pozitivan broj!\n");
        return 1;
    }

    Stog stog;
    Red red;

    inicijalizirajStog(&stog, kapacitet);
    inicijalizirajRed(&red);

    do {
        printf("\n========== GLAVNI IZBORNIK ==========\n");
        printf("1. Cirkularni stog\n");
        printf("2. Red s prioritetom\n");
        printf("0. Izlaz\n");
        printf("Odabir: ");
        scanf("%d", &izbor);

        switch (izbor) {

        case 1:
            do {
                printf("\n--- CIRKULARNI STOG ---\n");
                printf("1. PUSH - dodavanje\n");
                printf("2. POP - uklanjanje\n");
                printf("3. Ispis stoga\n");
                printf("0. Povratak\n");
                printf("Odabir: ");
                scanf("%d", &operacija);

                switch (operacija) {
                case 1:
                    push(&stog);
                    break;

                case 2:
                    pop(&stog);
                    break;

                case 3:
                    ispisiStog(&stog);
                    break;

                case 0:
                    break;

                default:
                    printf("Neispravan odabir!\n");
                }

            } while (operacija != 0);

            break;

        case 2:
            do {
                printf("\n--- RED S PRIORITETOM ---\n");
                printf("1. ENQUEUE - dodavanje\n");
                printf("2. DEQUEUE - uklanjanje\n");
                printf("3. Ispis reda\n");
                printf("0. Povratak\n");
                printf("Odabir: ");
                scanf("%d", &operacija);

                switch (operacija) {
                case 1:
                    enqueue(&red);
                    break;

                case 2:
                    dequeue(&red);
                    break;

                case 3:
                    ispisiRed(&red);
                    break;

                case 0:
                    break;

                default:
                    printf("Neispravan odabir!\n");
                }

            } while (operacija != 0);

            break;

        case 0:
            printf("Kraj programa!\n");
            break;

        default:
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 0);

    obrisiStog(&stog);
    obrisiRed(&red);

    return 0;
}
